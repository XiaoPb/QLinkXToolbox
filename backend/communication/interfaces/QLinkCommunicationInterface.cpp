#include "QLinkCommunicationInterface.h"
#include <QDebug>
#include <QDateTime>

QLinkCommunicationInterface::QLinkCommunicationInterface(const QString& name, const QString& description, QObject* parent)
    : QLinkICommunication(parent),
      m_name(name),
      m_description(description),
      m_version(1),
      m_status(QLinkSharedTypes::DISCONNECTED),
      m_heartbeatTimer(nullptr)
{
    initialize();
    qDebug() << "QLinkCommunicationInterface created:" << m_name;
}

QLinkCommunicationInterface::~QLinkCommunicationInterface()
{
    cleanup();
    qDebug() << "QLinkCommunicationInterface destroyed:" << m_name;
}

void QLinkCommunicationInterface::initialize()
{
    m_heartbeatTimer = new QTimer(this);
    m_heartbeatTimer->setInterval(5000); // 5秒心跳
    connect(m_heartbeatTimer, &QTimer::timeout, this, &QLinkCommunicationInterface::onHeartbeatTimeout);
    
    // 初始化默认配置
    m_config = QLinkSharedTypes::createDefaultConfig(QLinkSharedTypes::SERIAL);
    
    // 初始化统计信息
    resetStatistics();
}

void QLinkCommunicationInterface::cleanup()
{
    if (m_status != QLinkSharedTypes::DISCONNECTED) {
        disconnectFromDevice();
    }
    
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
        m_heartbeatTimer->deleteLater();
        m_heartbeatTimer = nullptr;
    }
}

QString QLinkCommunicationInterface::getName() const
{
    QMutexLocker locker(&m_mutex);
    return m_name;
}

QString QLinkCommunicationInterface::getDescription() const
{
    QMutexLocker locker(&m_mutex);
    return m_description;
}

int QLinkCommunicationInterface::getVersion() const
{
    QMutexLocker locker(&m_mutex);
    return m_version;
}

QLinkSharedTypes::CommunicationStatus QLinkCommunicationInterface::getStatus() const
{
    QMutexLocker locker(&m_mutex);
    return m_status;
}

bool QLinkCommunicationInterface::connectToDevice(const QLinkSharedTypes::CommunicationConfig& config)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status == QLinkSharedTypes::CONNECTED || m_status == QLinkSharedTypes::CONNECTING) {
        addError(1001, "Interface is already connected or connecting");
        return false;
    }
    
    if (!validateConfig(config)) {
        addError(1002, "Invalid configuration");
        return false;
    }
    
    setStatus(QLinkSharedTypes::CONNECTING);
    
    bool success = doConnect(config);
    
    if (success) {
        m_config = config;
        setStatus(QLinkSharedTypes::CONNECTED);
        startHeartbeatTimer();
        emit connected();
    } else {
        setStatus(QLinkSharedTypes::DISCONNECTED);
        emit connectionFailed(getLastError());
    }
    
    return success;
}

bool QLinkCommunicationInterface::disconnectFromDevice()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status == QLinkSharedTypes::DISCONNECTED) {
        return true; // 已经断开
    }
    
    setStatus(QLinkSharedTypes::DISCONNECTING);
    
    bool success = doDisconnect();
    
    if (success) {
        setStatus(QLinkSharedTypes::DISCONNECTED);
        stopHeartbeatTimer();
        emit disconnected();
    } else {
        setStatus(QLinkSharedTypes::CONNECTED); // 恢复连接状态
        addError(1003, "Failed to disconnect from device");
    }
    
    return success;
}

bool QLinkCommunicationInterface::isConnected() const
{
    QMutexLocker locker(&m_mutex);
    return m_status == QLinkSharedTypes::CONNECTED;
}

bool QLinkCommunicationInterface::sendData(const QByteArray& data)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status != QLinkSharedTypes::CONNECTED) {
        addError(1004, "Interface is not connected");
        return false;
    }
    
    bool success = doSendData(data);
    
    if (success) {
        updateStatistics(data.size(), 0);
        emit dataSent(data);
    } else {
        addError(1005, "Failed to send data");
    }
    
    return success;
}

QByteArray QLinkCommunicationInterface::receiveData()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status != QLinkSharedTypes::CONNECTED) {
        addError(1006, "Interface is not connected");
        return QByteArray();
    }
    
    QByteArray data = doReceiveData();
    
    if (!data.isEmpty()) {
        updateStatistics(0, data.size());
        emit dataReceived(data);
    }
    
    return data;
}

bool QLinkCommunicationInterface::sendPacket(const QLinkSharedTypes::DataPacket& packet)
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status != QLinkSharedTypes::CONNECTED) {
        addError(1007, "Interface is not connected");
        return false;
    }
    
    // 将数据包转换为字节数组发送
    QByteArray data = packet.toByteArray();
    bool success = doSendData(data);
    
    if (success) {
        updateStatistics(data.size(), 0);
        emit packetSent(packet);
    } else {
        addError(1008, "Failed to send packet");
    }
    
    return success;
}

QLinkSharedTypes::DataPacket QLinkCommunicationInterface::receivePacket()
{
    QMutexLocker locker(&m_mutex);
    
    if (m_status != QLinkSharedTypes::CONNECTED) {
        addError(1009, "Interface is not connected");
        return QLinkSharedTypes::DataPacket();
    }
    
    QByteArray data = doReceiveData();
    
    if (!data.isEmpty()) {
        updateStatistics(0, data.size());
        QLinkSharedTypes::DataPacket packet = QLinkSharedTypes::DataPacket::fromByteArray(data);
        emit packetReceived(packet);
        return packet;
    }
    
    return QLinkSharedTypes::DataPacket();
}

QList<QLinkSharedTypes::DeviceInfo> QLinkCommunicationInterface::discoverDevices()
{
    QMutexLocker locker(&m_mutex);
    
    QList<QLinkSharedTypes::DeviceInfo> devices = doDiscoverDevices();
    
    if (!devices.isEmpty()) {
        emit deviceListUpdated(devices);
    }
    
    return devices;
}

bool QLinkCommunicationInterface::setCurrentDevice(const QLinkSharedTypes::DeviceInfo& device)
{
    QMutexLocker locker(&m_mutex);
    
    bool success = doSetCurrentDevice(device);
    
    if (success) {
        m_currentDevice = device;
    } else {
        addError(1010, "Failed to set current device");
    }
    
    return success;
}

QLinkSharedTypes::DeviceInfo QLinkCommunicationInterface::getCurrentDevice() const
{
    QMutexLocker locker(&m_mutex);
    return m_currentDevice;
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationInterface::getConfig() const
{
    QMutexLocker locker(&m_mutex);
    return m_config;
}

bool QLinkCommunicationInterface::setConfig(const QLinkSharedTypes::CommunicationConfig& config)
{
    QMutexLocker locker(&m_mutex);
    
    if (!validateConfig(config)) {
        addError(1011, "Invalid configuration");
        return false;
    }
    
    m_config = config;
    return true;
}

bool QLinkCommunicationInterface::validateConfig(const QLinkSharedTypes::CommunicationConfig& config) const
{
    // 基本验证逻辑
    if (config.deviceName.isEmpty()) {
        return false;
    }
    
    if (config.baudRate <= 0) {
        return false;
    }
    
    if (config.timeoutMs < 0) {
        return false;
    }
    
    return true;
}

QString QLinkCommunicationInterface::getLastError() const
{
    QMutexLocker locker(&m_mutex);
    
    if (m_errors.isEmpty()) {
        return QString();
    }
    
    return m_errors.last().message;
}

int QLinkCommunicationInterface::getLastErrorCode() const
{
    QMutexLocker locker(&m_mutex);
    
    if (m_errors.isEmpty()) {
        return 0;
    }
    
    return m_errors.last().code;
}

void QLinkCommunicationInterface::clearErrors()
{
    QMutexLocker locker(&m_mutex);
    m_errors.clear();
}

QLinkSharedTypes::CommunicationStats QLinkCommunicationInterface::getStatistics() const
{
    QMutexLocker locker(&m_mutex);
    return m_stats;
}

void QLinkCommunicationInterface::resetStatistics()
{
    QMutexLocker locker(&m_mutex);
    
    m_stats.totalBytesSent = 0;
    m_stats.totalBytesReceived = 0;
    m_stats.bytesSent = 0;
    m_stats.bytesReceived = 0;
    m_stats.totalPacketsSent = 0;
    m_stats.totalPacketsReceived = 0;
    m_stats.packetsSent = 0;
    m_stats.packetsReceived = 0;
    m_stats.errorCount = 0;
    m_stats.warningCount = 0;
    m_stats.startTime = QDateTime::currentDateTime();
    m_stats.lastUpdateTime = QDateTime::currentDateTime();
    m_stats.connectionDuration = 0;
    m_stats.dataRate = 0.0;
}

void QLinkCommunicationInterface::setStatus(QLinkSharedTypes::CommunicationStatus status)
{
    if (m_status != status) {
        m_status = status;
        emit statusChanged(status);
    }
}

void QLinkCommunicationInterface::addError(int errorCode, const QString& errorMessage)
{
    QLinkSharedTypes::ErrorInfo error;
    error.code = errorCode;
    error.message = errorMessage;
    error.timestamp = QDateTime::currentDateTime();
    
    m_errors.append(error);
    m_stats.errorCount++;
    
    emit errorOccurred(errorCode, errorMessage);
}

void QLinkCommunicationInterface::addWarning(const QString& warningMessage)
{
    m_warnings.append(warningMessage);
    m_stats.warningCount++;
    
    emit warningOccurred(warningMessage);
}

void QLinkCommunicationInterface::updateStatistics(qint64 bytesSent, qint64 bytesReceived)
{
    QDateTime currentTime = QDateTime::currentDateTime();
    
    m_stats.totalBytesSent += bytesSent;
    m_stats.totalBytesReceived += bytesReceived;
    m_stats.bytesSent += bytesSent;
    m_stats.bytesReceived += bytesReceived;
    
    if (bytesSent > 0) {
        m_stats.totalPacketsSent++;
        m_stats.packetsSent++;
    }
    
    if (bytesReceived > 0) {
        m_stats.totalPacketsReceived++;
        m_stats.packetsReceived++;
    }
    
    // 计算数据速率
    qint64 timeDiff = m_stats.lastUpdateTime.msecsTo(currentTime);
    if (timeDiff > 0) {
        double totalBytes = bytesSent + bytesReceived;
        m_stats.dataRate = (totalBytes * 1000.0) / timeDiff; // bytes per second
    }
    
    m_stats.lastUpdateTime = currentTime;
    
    // 更新连接持续时间
    if (m_status == QLinkSharedTypes::CONNECTED) {
        m_stats.connectionDuration = m_stats.startTime.msecsTo(currentTime) / 1000; // seconds
    }
}

void QLinkCommunicationInterface::startHeartbeatTimer()
{
    if (m_heartbeatTimer) {
        m_heartbeatTimer->start();
    }
}

void QLinkCommunicationInterface::stopHeartbeatTimer()
{
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
    }
}

void QLinkCommunicationInterface::onHeartbeatTimeout()
{
    // 心跳超时处理，子类可以重写此方法
    // 默认实现：检查连接状态
    if (m_status == QLinkSharedTypes::CONNECTED) {
        // 可以发送心跳包或检查连接状态
        // 子类应该实现具体的心跳逻辑
    }
}

void QLinkCommunicationInterface::onDataAvailable()
{
    // 数据可用时的处理，子类可以重写此方法
    // 默认实现：读取数据并发出信号
    QByteArray data = receiveData();
    if (!data.isEmpty()) {
        emit dataReceived(data);
    }
}