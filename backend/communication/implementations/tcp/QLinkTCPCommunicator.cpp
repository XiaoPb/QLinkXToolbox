#include "QLinkTCPCommunicator.h"
#include <QDebug>
#include <QDateTime>
#include <QNetworkInterface>

QLinkTCPCommunicator::QLinkTCPCommunicator(QObject* parent)
    : QLinkCommunicationInterface("TCPCommunicator", "TCP/IP Communication Interface", parent),
      m_tcpSocket(nullptr),
      m_tcpServer(nullptr),
      m_heartbeatTimer(nullptr),
      m_reconnectTimer(nullptr),
      m_isServerMode(false),
      m_currentHost(""),
      m_currentPort(0),
      m_reconnectAttempts(0),
      m_maxReconnectAttempts(5)
{
    initializeSocket();
    qDebug() << "QLinkTCPCommunicator created";
}

QLinkTCPCommunicator::~QLinkTCPCommunicator()
{
    cleanupSocket();
    cleanupServer();
    qDebug() << "QLinkTCPCommunicator destroyed";
}

void QLinkTCPCommunicator::initializeSocket()
{
    m_tcpSocket = new QTcpSocket(this);
    m_heartbeatTimer = new QTimer(this);
    m_reconnectTimer = new QTimer(this);
    
    // 设置心跳定时器（30秒间隔）
    m_heartbeatTimer->setInterval(30000);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &QLinkTCPCommunicator::onHeartbeatTimeout);
    
    // 设置重连定时器（5秒间隔）
    m_reconnectTimer->setInterval(5000);
    connect(m_reconnectTimer, &QTimer::timeout, this, [this]() {
        if (m_reconnectAttempts < m_maxReconnectAttempts) {
            QLinkSharedTypes::CommunicationConfig config;
            config.deviceName = m_currentHost;
            config.port = m_currentPort;
            
            if (doConnect(config)) {
                m_reconnectTimer->stop();
                m_reconnectAttempts = 0;
            } else {
                m_reconnectAttempts++;
            }
        } else {
            m_reconnectTimer->stop();
            m_reconnectAttempts = 0;
            emit connectionFailed("Maximum reconnection attempts reached");
        }
    });
    
    // 连接socket信号
    connect(m_tcpSocket, &QTcpSocket::connected, this, [this]() {
        qDebug() << "TCP connected to" << m_currentHost << ":" << m_currentPort;
        m_heartbeatTimer->start();
        m_reconnectTimer->stop();
        m_reconnectAttempts = 0;
        emit connectionEstablished();
    });
    
    connect(m_tcpSocket, &QTcpSocket::disconnected, this, [this]() {
        qDebug() << "TCP disconnected from" << m_currentHost << ":" << m_currentPort;
        m_heartbeatTimer->stop();
        emit connectionLost();
        
        // 如果不是主动断开，则尝试重连
        if (m_tcpSocket->state() == QAbstractSocket::UnconnectedState && 
            !m_currentHost.isEmpty() && m_currentPort > 0) {
            m_reconnectTimer->start();
        }
    });
    
    connect(m_tcpSocket, &QTcpSocket::readyRead, this, &QLinkTCPCommunicator::onDataAvailable);
    connect(m_tcpSocket, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
            this, &QLinkTCPCommunicator::onSocketError);
}

void QLinkTCPCommunicator::cleanupSocket()
{
    if (m_tcpSocket) {
        if (m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
            m_tcpSocket->disconnectFromHost();
            if (m_tcpSocket->state() != QAbstractSocket::UnconnectedState) {
                m_tcpSocket->waitForDisconnected(3000);
            }
        }
        m_tcpSocket->deleteLater();
        m_tcpSocket = nullptr;
    }
    
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
        m_heartbeatTimer->deleteLater();
        m_heartbeatTimer = nullptr;
    }
    
    if (m_reconnectTimer) {
        m_reconnectTimer->stop();
        m_reconnectTimer->deleteLater();
        m_reconnectTimer = nullptr;
    }
}

void QLinkTCPCommunicator::initializeServer()
{
    m_tcpServer = new QTcpServer(this);
    
    connect(m_tcpServer, &QTcpServer::newConnection, 
            this, &QLinkTCPCommunicator::onNewConnection);
    
    connect(m_tcpServer, QOverload<QAbstractSocket::SocketError>::of(&QTcpServer::acceptError),
            this, &QLinkTCPCommunicator::onServerError);
}

void QLinkTCPCommunicator::cleanupServer()
{
    if (m_tcpServer) {
        if (m_tcpServer->isListening()) {
            m_tcpServer->close();
        }
        
        // 断开所有客户端连接
        for (QTcpSocket* client : m_connectedClients) {
            if (client->state() == QAbstractSocket::ConnectedState) {
                client->disconnectFromHost();
            }
            client->deleteLater();
        }
        m_connectedClients.clear();
        
        m_tcpServer->deleteLater();
        m_tcpServer = nullptr;
    }
}

bool QLinkTCPCommunicator::doConnect(const QLinkSharedTypes::CommunicationConfig& config)
{
    if (!configureSocket(config)) {
        addError(3001, "Failed to configure TCP socket");
        return false;
    }
    
    m_isServerMode = false;
    
    // 连接到服务器
    m_tcpSocket->connectToHost(m_currentHost, m_currentPort);
    
    if (!m_tcpSocket->waitForConnected(config.timeoutMs)) {
        QString errorMsg = QString("Failed to connect to %1:%2 - %3")
                          .arg(m_currentHost)
                          .arg(m_currentPort)
                          .arg(m_tcpSocket->errorString());
        addError(3002, errorMsg);
        return false;
    }
    
    return true;
}

bool QLinkTCPCommunicator::doDisconnect()
{
    if (m_isServerMode) {
        return stopServer();
    } else {
        if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
            m_tcpSocket->disconnectFromHost();
            if (m_tcpSocket->state() != QAbstractSocket::UnconnectedState) {
                m_tcpSocket->waitForDisconnected(3000);
            }
            return true;
        }
    }
    
    return false;
}

bool QLinkTCPCommunicator::doSendData(const QByteArray& data)
{
    if (m_isServerMode) {
        // 服务器模式：向所有连接的客户端发送数据
        if (m_connectedClients.isEmpty()) {
            addError(3003, "No clients connected to send data");
            return false;
        }
        
        bool success = true;
        for (QTcpSocket* client : m_connectedClients) {
            if (client->state() == QAbstractSocket::ConnectedState) {
                qint64 bytesWritten = client->write(data);
                if (bytesWritten == -1 || !client->waitForBytesWritten(5000)) {
                    success = false;
                    addError(3004, QString("Failed to send data to client: %1").arg(client->errorString()));
                }
            }
        }
        
        return success;
    } else {
        // 客户端模式
        if (!m_tcpSocket || m_tcpSocket->state() != QAbstractSocket::ConnectedState) {
            addError(3005, "TCP socket is not connected");
            return false;
        }
        
        qint64 bytesWritten = m_tcpSocket->write(data);
        
        if (bytesWritten == -1) {
            QString errorMsg = QString("Failed to write data to TCP socket: %1").arg(m_tcpSocket->errorString());
            addError(3006, errorMsg);
            return false;
        }
        
        // 等待数据写入完成
        if (!m_tcpSocket->waitForBytesWritten(5000)) {
            addError(3007, "Timeout while writing data to TCP socket");
            return false;
        }
        
        qDebug() << "Data sent via TCP:" << bytesWritten << "bytes";
        return true;
    }
}

QByteArray QLinkTCPCommunicator::doReceiveData()
{
    if (m_isServerMode) {
        // 服务器模式：返回所有客户端的数据（合并）
        QByteArray allData;
        for (QTcpSocket* client : m_connectedClients) {
            if (client->bytesAvailable() > 0) {
                QByteArray data = client->readAll();
                allData.append(data);
            }
        }
        
        if (!allData.isEmpty()) {
            qDebug() << "Data received from TCP clients:" << allData.size() << "bytes";
        }
        
        return allData;
    } else {
        // 客户端模式
        if (!m_tcpSocket || m_tcpSocket->state() != QAbstractSocket::ConnectedState) {
            return QByteArray();
        }
        
        QByteArray data = m_tcpSocket->readAll();
        
        if (!data.isEmpty()) {
            qDebug() << "Data received via TCP:" << data.size() << "bytes";
        }
        
        return data;
    }
}

QList<QLinkSharedTypes::DeviceInfo> QLinkTCPCommunicator::doDiscoverDevices()
{
    QList<QLinkSharedTypes::DeviceInfo> devices;
    
    // 获取本地网络接口信息
    QList<QNetworkInterface> interfaces = QNetworkInterface::allInterfaces();
    
    for (const QNetworkInterface& interface : interfaces) {
        if (interface.isValid() && interface.flags().testFlag(QNetworkInterface::IsUp) &&
            !interface.flags().testFlag(QNetworkInterface::IsLoopback)) {
            
            QList<QNetworkAddressEntry> addresses = interface.addressEntries();
            for (const QNetworkAddressEntry& address : addresses) {
                if (address.ip().protocol() == QAbstractSocket::IPv4Protocol) {
                    QLinkSharedTypes::DeviceInfo device;
                    device.deviceId = address.ip().toString();
                    device.deviceName = interface.humanReadableName();
                    device.deviceType = QLinkSharedTypes::TCP;
                    device.isAvailable = true;
                    device.ipAddress = address.ip().toString();
                    device.netmask = address.netmask().toString();
                    device.macAddress = interface.hardwareAddress();
                    
                    devices.append(device);
                }
            }
        }
    }
    
    qDebug() << "Discovered" << devices.size() << "network interfaces";
    return devices;
}

bool QLinkTCPCommunicator::doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device)
{
    if (device.deviceType != QLinkSharedTypes::TCP) {
        addError(3008, "Device type is not TCP");
        return false;
    }
    
    // 设置当前设备，实际连接在doConnect中完成
    return true;
}

bool QLinkTCPCommunicator::configureSocket(const QLinkSharedTypes::CommunicationConfig& config)
{
    if (!m_tcpSocket) {
        return false;
    }
    
    m_currentHost = config.deviceName;
    m_currentPort = config.port;
    
    return true;
}

bool QLinkTCPCommunicator::startServer(int port)
{
    if (!m_tcpServer) {
        initializeServer();
    }
    
    if (m_tcpServer->isListening()) {
        addError(3009, "Server is already running");
        return false;
    }
    
    if (!m_tcpServer->listen(QHostAddress::Any, port)) {
        QString errorMsg = QString("Failed to start TCP server on port %1: %2")
                          .arg(port)
                          .arg(m_tcpServer->errorString());
        addError(3010, errorMsg);
        return false;
    }
    
    m_isServerMode = true;
    m_currentPort = port;
    
    qDebug() << "TCP server started on port" << port;
    return true;
}

bool QLinkTCPCommunicator::stopServer()
{
    if (!m_tcpServer || !m_tcpServer->isListening()) {
        addError(3011, "Server is not running");
        return false;
    }
    
    m_tcpServer->close();
    m_isServerMode = false;
    
    // 断开所有客户端连接
    for (QTcpSocket* client : m_connectedClients) {
        if (client->state() == QAbstractSocket::ConnectedState) {
            client->disconnectFromHost();
        }
        client->deleteLater();
    }
    m_connectedClients.clear();
    
    qDebug() << "TCP server stopped";
    return true;
}

bool QLinkTCPCommunicator::isServerRunning() const
{
    return m_tcpServer && m_tcpServer->isListening();
}

QList<QTcpSocket*> QLinkTCPCommunicator::getConnectedClients() const
{
    return m_connectedClients;
}

void QLinkTCPCommunicator::disconnectClient(QTcpSocket* client)
{
    if (client && m_connectedClients.contains(client)) {
        if (client->state() == QAbstractSocket::ConnectedState) {
            client->disconnectFromHost();
        }
        removeClient(client);
    }
}

void QLinkTCPCommunicator::addClient(QTcpSocket* client)
{
    if (!m_connectedClients.contains(client)) {
        m_connectedClients.append(client);
        
        connect(client, &QTcpSocket::disconnected, 
                this, &QLinkTCPCommunicator::onClientDisconnected);
        connect(client, &QTcpSocket::readyRead, 
                this, &QLinkTCPCommunicator::onClientDataReady);
        connect(client, QOverload<QAbstractSocket::SocketError>::of(&QAbstractSocket::errorOccurred),
                this, &QLinkTCPCommunicator::onSocketError);
        
        qDebug() << "Client connected:" << client->peerAddress().toString() << ":" << client->peerPort();
        emit connectionEstablished();
    }
}

void QLinkTCPCommunicator::removeClient(QTcpSocket* client)
{
    if (m_connectedClients.contains(client)) {
        m_connectedClients.removeOne(client);
        client->deleteLater();
        
        qDebug() << "Client disconnected:" << client->peerAddress().toString() << ":" << client->peerPort();
        
        if (m_connectedClients.isEmpty()) {
            emit connectionLost();
        }
    }
}

void QLinkTCPCommunicator::onHeartbeatTimeout()
{
    if (m_isServerMode) {
        // 服务器模式：检查所有客户端连接状态
        for (QTcpSocket* client : m_connectedClients) {
            if (client->state() != QAbstractSocket::ConnectedState) {
                removeClient(client);
            }
        }
    } else {
        // 客户端模式：发送心跳包
        if (m_tcpSocket && m_tcpSocket->state() == QAbstractSocket::ConnectedState) {
            QByteArray heartbeatData = "PING\r\n";
            if (m_tcpSocket->write(heartbeatData) == -1) {
                addError(3012, "Heartbeat failed - connection may be lost");
            }
        }
    }
}

void QLinkTCPCommunicator::onDataAvailable()
{
    QByteArray data = doReceiveData();
    if (!data.isEmpty()) {
        emit dataReceived(data);
    }
}

void QLinkTCPCommunicator::onNewConnection()
{
    while (m_tcpServer->hasPendingConnections()) {
        QTcpSocket* client = m_tcpServer->nextPendingConnection();
        addClient(client);
    }
}

void QLinkTCPCommunicator::onClientDisconnected()
{
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender());
    if (client) {
        removeClient(client);
    }
}

void QLinkTCPCommunicator::onClientDataReady()
{
    QTcpSocket* client = qobject_cast<QTcpSocket*>(sender());
    if (client && client->bytesAvailable() > 0) {
        QByteArray data = client->readAll();
        if (!data.isEmpty()) {
            m_receiveBuffer.append(data);
            emit dataReceived(data);
        }
    }
}

void QLinkTCPCommunicator::onSocketError(QAbstractSocket::SocketError error)
{
    QTcpSocket* socket = qobject_cast<QTcpSocket*>(sender());
    QString errorMsg;
    
    if (socket) {
        errorMsg = QString("Socket error: %1 - %2")
                  .arg(error)
                  .arg(socket->errorString());
    } else {
        errorMsg = QString("Socket error: %1").arg(error);
    }
    
    addError(3013 + error, errorMsg);
    
    // 如果是客户端连接错误，可能需要重连
    if (!m_isServerMode && error == QAbstractSocket::RemoteHostClosedError) {
        m_reconnectTimer->start();
    }
}

void QLinkTCPCommunicator::onServerError(QAbstractSocket::SocketError error)
{
    QString errorMsg = QString("Server error: %1 - %2")
                      .arg(error)
                      .arg(m_tcpServer->errorString());
    
    addError(3100 + error, errorMsg);
}