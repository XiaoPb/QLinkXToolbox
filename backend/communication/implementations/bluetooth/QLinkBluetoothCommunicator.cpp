#include "QLinkBluetoothCommunicator.h"
#include <QDebug>
#include <QLinkSharedTypes.h>

QLinkBluetoothCommunicator::QLinkBluetoothCommunicator(QObject* parent)
    : QLinkCommunicationInterface(parent)
    , m_scanner(nullptr)
    , m_bluetoothSocket(nullptr)
    , m_heartbeatTimer(nullptr)
{
    qDebug() << "QLinkBluetoothCommunicator created";
    initializeBluetooth();
}

QLinkBluetoothCommunicator::~QLinkBluetoothCommunicator()
{
    qDebug() << "QLinkBluetoothCommunicator destroyed";
    cleanupBluetooth();
}

void QLinkBluetoothCommunicator::initializeBluetooth()
{
    m_scanner = new QLinkBluetoothScanner(this);
    m_heartbeatTimer = new QTimer(this);
    
    // 连接扫描器信号槽
    connectScannerSignals();
    
    // 连接心跳定时器
    connect(m_heartbeatTimer, &QTimer::timeout,
            this, &QLinkBluetoothCommunicator::onHeartbeatTimeout);
    
    m_heartbeatTimer->setInterval(5000); // 5秒心跳
}

void QLinkBluetoothCommunicator::cleanupBluetooth()
{
    if (m_bluetoothSocket) {
        m_bluetoothSocket->close();
        m_bluetoothSocket->deleteLater();
        m_bluetoothSocket = nullptr;
    }
    
    if (m_scanner) {
        disconnectScannerSignals();
        m_scanner->deleteLater();
        m_scanner = nullptr;
    }
    
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
        m_heartbeatTimer->deleteLater();
        m_heartbeatTimer = nullptr;
    }
}

bool QLinkBluetoothCommunicator::doConnect(const QLinkSharedTypes::CommunicationConfig& config)
{
    if (!configureBluetooth(config)) {
        qWarning() << "Failed to configure bluetooth";
        return false;
    }
    
    if (m_currentDeviceAddress.isEmpty()) {
        qWarning() << "No device address specified";
        return false;
    }
    
    // 创建蓝牙socket
    QBluetoothUuid serviceUuid = stringToUuid(m_currentServiceUuid);
    m_bluetoothSocket = new QBluetoothSocket(QBluetoothServiceInfo::RfcommProtocol, this);
    
    connect(m_bluetoothSocket, &QBluetoothSocket::connected,
            this, &QLinkBluetoothCommunicator::onSocketConnected);
    connect(m_bluetoothSocket, &QBluetoothSocket::disconnected,
            this, &QLinkBluetoothCommunicator::onSocketDisconnected);
    connect(m_bluetoothSocket, &QBluetoothSocket::errorOccurred,
            this, &QLinkBluetoothCommunicator::onSocketError);
    connect(m_bluetoothSocket, &QBluetoothSocket::readyRead,
            this, &QLinkBluetoothCommunicator::onSocketReadyRead);
    
    // 连接设备
    QBluetoothAddress address(m_currentDeviceAddress);
    m_bluetoothSocket->connectToService(address, serviceUuid);
    
    return true;
}

bool QLinkBluetoothCommunicator::doDisconnect()
{
    if (m_bluetoothSocket && m_bluetoothSocket->state() == QBluetoothSocket::ConnectedState) {
        m_bluetoothSocket->disconnectFromService();
        return true;
    }
    return false;
}

bool QLinkBluetoothCommunicator::doSendData(const QByteArray& data)
{
    if (!m_bluetoothSocket || m_bluetoothSocket->state() != QBluetoothSocket::ConnectedState) {
        qWarning() << "Bluetooth socket not connected";
        return false;
    }
    
    qint64 bytesWritten = m_bluetoothSocket->write(data);
    if (bytesWritten == -1) {
        qWarning() << "Failed to write data to bluetooth socket";
        return false;
    }
    
    qDebug() << "Data sent via bluetooth:" << bytesWritten << "bytes";
    return true;
}

QByteArray QLinkBluetoothCommunicator::doReceiveData()
{
    QByteArray data = m_receiveBuffer;
    m_receiveBuffer.clear();
    return data;
}

QList<QLinkSharedTypes::DeviceInfo> QLinkBluetoothCommunicator::doDiscoverDevices()
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return QList<QLinkSharedTypes::DeviceInfo>();
    }
    
    // 使用扫描器进行设备发现
    if (!m_scanner->startScan(10000)) {
        qWarning() << "Failed to start device scan";
        return QList<QLinkSharedTypes::DeviceInfo>();
    }
    
    // 等待扫描完成
    QEventLoop loop;
    connect(m_scanner, &QLinkBluetoothScanner::scanFinished, &loop, &QEventLoop::quit);
    connect(m_scanner, &QLinkBluetoothScanner::scanError, &loop, &QEventLoop::quit);
    loop.exec();
    
    return m_scanner->getDiscoveredDevices();
}

bool QLinkBluetoothCommunicator::doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device)
{
    if (device.deviceType != QLinkSharedTypes::DeviceType::Bluetooth) {
        qWarning() << "Device type mismatch";
        return false;
    }
    
    m_currentDeviceAddress = device.deviceAddress;
    qDebug() << "Current device set to:" << m_currentDeviceAddress;
    
    // 开始服务发现
    if (m_scanner) {
        m_scanner->discoverServices(m_currentDeviceAddress);
    }
    
    return true;
}

QList<QLinkSharedTypes::DeviceInfo> QLinkBluetoothCommunicator::getPairedDevices() const
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return QList<QLinkSharedTypes::DeviceInfo>();
    }
    return m_scanner->getPairedDevices();
}

bool QLinkBluetoothCommunicator::pairDevice(const QString& deviceAddress)
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return false;
    }
    return m_scanner->pairDevice(deviceAddress);
}

bool QLinkBluetoothCommunicator::unpairDevice(const QString& deviceAddress)
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return false;
    }
    return m_scanner->unpairDevice(deviceAddress);
}

QString QLinkBluetoothCommunicator::getLocalDeviceName() const
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return QString();
    }
    return m_scanner->getLocalDeviceName();
}

bool QLinkBluetoothCommunicator::isBluetoothAvailable() const
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return false;
    }
    return m_scanner->isBluetoothAvailable();
}

// 扫描控制方法
bool QLinkBluetoothCommunicator::startDeviceScan(int timeoutMs)
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return false;
    }
    return m_scanner->startScan(timeoutMs);
}

void QLinkBluetoothCommunicator::stopDeviceScan()
{
    if (m_scanner) {
        m_scanner->stopScan();
    }
}

bool QLinkBluetoothCommunicator::isScanning() const
{
    if (!m_scanner) {
        return false;
    }
    return m_scanner->isScanning();
}

void QLinkBluetoothCommunicator::discoverServices(const QString& deviceAddress)
{
    if (m_scanner) {
        m_scanner->discoverServices(deviceAddress);
    }
}

QList<QBluetoothServiceInfo> QLinkBluetoothCommunicator::getDiscoveredServices() const
{
    if (!m_scanner) {
        qWarning() << "Scanner not initialized";
        return QList<QBluetoothServiceInfo>();
    }
    return m_scanner->getDiscoveredServices();
}

// 扫描器信号连接方法
void QLinkBluetoothCommunicator::connectScannerSignals()
{
    if (!m_scanner) {
        return;
    }
    
    connect(m_scanner, &QLinkBluetoothScanner::deviceDiscovered,
            this, &QLinkBluetoothCommunicator::onScannerDeviceDiscovered);
    connect(m_scanner, &QLinkBluetoothScanner::deviceLost,
            this, &QLinkBluetoothCommunicator::onScannerDeviceLost);
    connect(m_scanner, &QLinkBluetoothScanner::scanStarted,
            this, &QLinkBluetoothCommunicator::onScannerScanStarted);
    connect(m_scanner, &QLinkBluetoothScanner::scanFinished,
            this, &QLinkBluetoothCommunicator::onScannerScanFinished);
    connect(m_scanner, &QLinkBluetoothScanner::scanError,
            this, &QLinkBluetoothCommunicator::onScannerScanError);
    connect(m_scanner, &QLinkBluetoothScanner::serviceDiscovered,
            this, &QLinkBluetoothCommunicator::onScannerServiceDiscovered);
    connect(m_scanner, &QLinkBluetoothScanner::bluetoothStatusChanged,
            this, &QLinkBluetoothCommunicator::onScannerBluetoothStatusChanged);
}

void QLinkBluetoothCommunicator::disconnectScannerSignals()
{
    if (!m_scanner) {
        return;
    }
    
    disconnect(m_scanner, &QLinkBluetoothScanner::deviceDiscovered,
               this, &QLinkBluetoothCommunicator::onScannerDeviceDiscovered);
    disconnect(m_scanner, &QLinkBluetoothScanner::deviceLost,
               this, &QLinkBluetoothCommunicator::onScannerDeviceLost);
    disconnect(m_scanner, &QLinkBluetoothScanner::scanStarted,
               this, &QLinkBluetoothCommunicator::onScannerScanStarted);
    disconnect(m_scanner, &QLinkBluetoothScanner::scanFinished,
               this, &QLinkBluetoothCommunicator::onScannerScanFinished);
    disconnect(m_scanner, &QLinkBluetoothScanner::scanError,
               this, &QLinkBluetoothCommunicator::onScannerScanError);
    disconnect(m_scanner, &QLinkBluetoothScanner::serviceDiscovered,
               this, &QLinkBluetoothCommunicator::onScannerServiceDiscovered);
    disconnect(m_scanner, &QLinkBluetoothScanner::bluetoothStatusChanged,
               this, &QLinkBluetoothCommunicator::onScannerBluetoothStatusChanged);
}

// 扫描器相关槽函数实现
void QLinkBluetoothCommunicator::onScannerDeviceDiscovered(const QLinkSharedTypes::DeviceInfo& device)
{
    qDebug() << "Device discovered via scanner:" << device.deviceName;
    emit deviceDiscovered(device);
}

void QLinkBluetoothCommunicator::onScannerDeviceLost(const QLinkSharedTypes::DeviceInfo& device)
{
    qDebug() << "Device lost via scanner:" << device.deviceName;
    emit deviceLost(device);
}

void QLinkBluetoothCommunicator::onScannerScanStarted()
{
    qDebug() << "Scan started via scanner";
    emit scanStarted();
}

void QLinkBluetoothCommunicator::onScannerScanFinished(const QList<QLinkSharedTypes::DeviceInfo>& devices)
{
    qDebug() << "Scan finished via scanner, found" << devices.size() << "devices";
    emit scanFinished(devices);
}

void QLinkBluetoothCommunicator::onScannerScanError(const QString& error)
{
    qWarning() << "Scan error via scanner:" << error;
    emit scanError(error);
}

void QLinkBluetoothCommunicator::onScannerServiceDiscovered(const QBluetoothServiceInfo& service)
{
    qDebug() << "Service discovered via scanner:" << service.serviceName();
    emit serviceDiscovered(service);
}

void QLinkBluetoothCommunicator::onScannerBluetoothStatusChanged(bool available)
{
    qDebug() << "Bluetooth status changed via scanner:" << available;
    emit bluetoothStatusChanged(available);
}

void QLinkBluetoothCommunicator::onHeartbeatTimeout()
{
    if (m_bluetoothSocket && m_bluetoothSocket->state() == QBluetoothSocket::ConnectedState) {
        // 发送心跳包
        QByteArray heartbeat = "HEARTBEAT";
        doSendData(heartbeat);
    }
}

void QLinkBluetoothCommunicator::onDataAvailable()
{
    // 数据可用时触发信号
    emit dataReceived(doReceiveData());
}

void QLinkBluetoothCommunicator::onDeviceDiscovered(const QBluetoothDeviceInfo& device)
{
    qDebug() << "Bluetooth device discovered:" << device.name() << device.address().toString();
}

void QLinkBluetoothCommunicator::onDiscoveryFinished()
{
    m_isDiscovering = false;
    qDebug() << "Bluetooth device discovery finished";
}

void QLinkBluetoothCommunicator::onDiscoveryError(QBluetoothDeviceDiscoveryAgent::Error error)
{
    m_isDiscovering = false;
    qWarning() << "Bluetooth discovery error:" << error;
}

void QLinkBluetoothCommunicator::onSocketConnected()
{
    qDebug() << "Bluetooth socket connected";
    m_heartbeatTimer->start();
    emit connected();
}

void QLinkBluetoothCommunicator::onSocketDisconnected()
{
    qDebug() << "Bluetooth socket disconnected";
    m_heartbeatTimer->stop();
    emit disconnected();
}

void QLinkBluetoothCommunicator::onSocketError(QBluetoothSocket::SocketError error)
{
    qWarning() << "Bluetooth socket error:" << error;
    emit errorOccurred(QString("Bluetooth socket error: %1").arg(error));
}

void QLinkBluetoothCommunicator::onSocketReadyRead()
{
    if (m_bluetoothSocket) {
        QByteArray data = m_bluetoothSocket->readAll();
        m_receiveBuffer.append(data);
        qDebug() << "Bluetooth data received:" << data.size() << "bytes";
        emit dataReceived(data);
    }
}

void QLinkBluetoothCommunicator::onServiceDiscovered(const QBluetoothServiceInfo& service)
{
    qDebug() << "Bluetooth service discovered:" << service.serviceName() << service.serviceUuid().toString();
}

bool QLinkBluetoothCommunicator::configureBluetooth(const QLinkSharedTypes::CommunicationConfig& config)
{
    // 从配置中提取蓝牙相关参数
    if (config.contains("deviceAddress")) {
        m_currentDeviceAddress = config.value("deviceAddress").toString();
    }
    
    if (config.contains("serviceUuid")) {
        m_currentServiceUuid = config.value("serviceUuid").toString();
    }
    
    return true;
}

QBluetoothUuid QLinkBluetoothCommunicator::stringToUuid(const QString& uuidString) const
{
    if (uuidString.isEmpty()) {
        // 默认的串口服务UUID
        return QBluetoothUuid(QBluetoothUuid::SerialPort);
    }
    return QBluetoothUuid(uuidString);
}

void QLinkBluetoothCommunicator::startServiceDiscovery(const QString& deviceAddress)
{
    QBluetoothAddress address(deviceAddress);
    m_serviceAgent->setRemoteAddress(address);
    m_serviceAgent->start(QBluetoothServiceDiscoveryAgent::FullDiscovery);
}