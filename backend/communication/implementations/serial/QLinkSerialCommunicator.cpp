#include "QLinkSerialCommunicator.h"
#include <QDebug>
#include <QDateTime>

QLinkSerialCommunicator::QLinkSerialCommunicator(QObject* parent)
    : QLinkCommunicationInterface("SerialCommunicator", "Serial Port Communication Interface", parent),
      m_serialPort(nullptr),
      m_readTimer(nullptr)
{
    initializeSerialPort();
    qDebug() << "QLinkSerialCommunicator created";
}

QLinkSerialCommunicator::~QLinkSerialCommunicator()
{
    cleanupSerialPort();
    qDebug() << "QLinkSerialCommunicator destroyed";
}

void QLinkSerialCommunicator::initializeSerialPort()
{
    m_serialPort = new QSerialPort(this);
    m_readTimer = new QTimer(this);
    
    // 设置读取定时器，用于定期读取串口数据
    m_readTimer->setInterval(10); // 10ms读取间隔
    connect(m_readTimer, &QTimer::timeout, this, &QLinkSerialCommunicator::onSerialDataReady);
    
    // 连接串口错误信号
    connect(m_serialPort, &QSerialPort::errorOccurred, this, &QLinkSerialCommunicator::onSerialError);
    
    // 连接串口数据就绪信号
    connect(m_serialPort, &QSerialPort::readyRead, this, &QLinkSerialCommunicator::onSerialDataReady);
}

void QLinkSerialCommunicator::cleanupSerialPort()
{
    if (m_serialPort && m_serialPort->isOpen()) {
        m_serialPort->close();
    }
    
    if (m_readTimer) {
        m_readTimer->stop();
        m_readTimer->deleteLater();
        m_readTimer = nullptr;
    }
    
    if (m_serialPort) {
        m_serialPort->deleteLater();
        m_serialPort = nullptr;
    }
}

bool QLinkSerialCommunicator::doConnect(const QLinkSharedTypes::CommunicationConfig& config)
{
    if (!configureSerialPort(config)) {
        addError(2001, "Failed to configure serial port");
        return false;
    }
    
    if (!m_serialPort->open(QIODevice::ReadWrite)) {
        QString errorMsg = QString("Failed to open serial port: %1").arg(m_serialPort->errorString());
        addError(2002, errorMsg);
        return false;
    }
    
    // 启动读取定时器
    m_readTimer->start();
    
    qDebug() << "Serial port connected:" << m_serialPort->portName();
    return true;
}

bool QLinkSerialCommunicator::doDisconnect()
{
    if (m_serialPort && m_serialPort->isOpen()) {
        m_serialPort->close();
        m_readTimer->stop();
        m_receiveBuffer.clear();
        
        qDebug() << "Serial port disconnected:" << m_serialPort->portName();
        return true;
    }
    
    return false;
}

bool QLinkSerialCommunicator::doSendData(const QByteArray& data)
{
    if (!m_serialPort || !m_serialPort->isOpen()) {
        addError(2003, "Serial port is not open");
        return false;
    }
    
    qint64 bytesWritten = m_serialPort->write(data);
    
    if (bytesWritten == -1) {
        QString errorMsg = QString("Failed to write data to serial port: %1").arg(m_serialPort->errorString());
        addError(2004, errorMsg);
        return false;
    }
    
    // 等待数据写入完成
    if (!m_serialPort->waitForBytesWritten(5000)) { // 5秒超时
        addError(2005, "Timeout while writing data to serial port");
        return false;
    }
    
    qDebug() << "Data sent to serial port:" << bytesWritten << "bytes";
    return true;
}

QByteArray QLinkSerialCommunicator::doReceiveData()
{
    if (!m_serialPort || !m_serialPort->isOpen()) {
        return QByteArray();
    }
    
    // 读取所有可用数据
    QByteArray data = m_serialPort->readAll();
    
    if (!data.isEmpty()) {
        qDebug() << "Data received from serial port:" << data.size() << "bytes";
    }
    
    return data;
}

QList<QLinkSharedTypes::DeviceInfo> QLinkSerialCommunicator::doDiscoverDevices()
{
    QList<QLinkSharedTypes::DeviceInfo> devices;
    
    // 获取所有可用的串口
    QList<QSerialPortInfo> availablePorts = QSerialPortInfo::availablePorts();
    
    for (const QSerialPortInfo& portInfo : availablePorts) {
        QLinkSharedTypes::DeviceInfo device;
        device.deviceId = portInfo.portName();
        device.deviceName = portInfo.description();
        device.deviceType = QLinkSharedTypes::SERIAL;
        device.isAvailable = !portInfo.isBusy();
        device.vendorId = portInfo.hasVendorIdentifier() ? QString::number(portInfo.vendorIdentifier(), 16) : "";
        device.productId = portInfo.hasProductIdentifier() ? QString::number(portInfo.productIdentifier(), 16) : "";
        device.serialNumber = portInfo.serialNumber();
        
        devices.append(device);
    }
    
    qDebug() << "Discovered" << devices.size() << "serial devices";
    return devices;
}

bool QLinkSerialCommunicator::doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device)
{
    if (device.deviceType != QLinkSharedTypes::SERIAL) {
        addError(2006, "Device type is not serial");
        return false;
    }
    
    // 设置当前设备，实际连接在doConnect中完成
    return true;
}

bool QLinkSerialCommunicator::configureSerialPort(const QLinkSharedTypes::CommunicationConfig& config)
{
    if (!m_serialPort) {
        return false;
    }
    
    // 设置串口参数
    m_serialPort->setPortName(config.deviceName);
    m_serialPort->setBaudRate(config.baudRate);
    m_serialPort->setDataBits(intToDataBits(config.dataBits));
    m_serialPort->setParity(intToParity(config.parity));
    m_serialPort->setStopBits(intToStopBits(config.stopBits));
    m_serialPort->setFlowControl(intToFlowControl(config.flowControl));
    
    return true;
}

QSerialPort::DataBits QLinkSerialCommunicator::intToDataBits(int dataBits)
{
    switch (dataBits) {
    case 5: return QSerialPort::Data5;
    case 6: return QSerialPort::Data6;
    case 7: return QSerialPort::Data7;
    case 8: return QSerialPort::Data8;
    default: return QSerialPort::Data8;
    }
}

QSerialPort::Parity QLinkSerialCommunicator::intToParity(int parity)
{
    switch (parity) {
    case 0: return QSerialPort::NoParity;
    case 1: return QSerialPort::EvenParity;
    case 2: return QSerialPort::OddParity;
    case 3: return QSerialPort::SpaceParity;
    case 4: return QSerialPort::MarkParity;
    default: return QSerialPort::NoParity;
    }
}

QSerialPort::StopBits QLinkSerialCommunicator::intToStopBits(int stopBits)
{
    switch (stopBits) {
    case 1: return QSerialPort::OneStop;
    case 2: return QSerialPort::TwoStop;
    case 3: return QSerialPort::OneAndHalfStop;
    default: return QSerialPort::OneStop;
    }
}

QSerialPort::FlowControl QLinkSerialCommunicator::intToFlowControl(int flowControl)
{
    switch (flowControl) {
    case 0: return QSerialPort::NoFlowControl;
    case 1: return QSerialPort::HardwareControl;
    case 2: return QSerialPort::SoftwareControl;
    default: return QSerialPort::NoFlowControl;
    }
}

void QLinkSerialCommunicator::onHeartbeatTimeout()
{
    // 串口心跳处理：检查连接状态
    if (m_serialPort && m_serialPort->isOpen()) {
        // 可以发送心跳包或检查连接状态
        // 这里可以发送一个简单的测试包来验证连接
        QByteArray heartbeatData = "\r\n";
        if (m_serialPort->write(heartbeatData) == -1) {
            // 连接可能已断开
            addError(2007, "Heartbeat failed - connection may be lost");
        }
    }
}

void QLinkSerialCommunicator::onDataAvailable()
{
    // 数据可用时的处理
    QByteArray data = doReceiveData();
    if (!data.isEmpty()) {
        emit dataReceived(data);
    }
}

void QLinkSerialCommunicator::onSerialDataReady()
{
    // 串口数据就绪时的处理
    if (m_serialPort && m_serialPort->bytesAvailable() > 0) {
        QByteArray data = m_serialPort->readAll();
        if (!data.isEmpty()) {
            m_receiveBuffer.append(data);
            emit dataReceived(data);
            
            // 可以在这里添加数据包解析逻辑
            // 例如：检测完整的数据包并发出packetReceived信号
        }
    }
}

void QLinkSerialCommunicator::onSerialError(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError) {
        QString errorMsg = QString("Serial port error: %1 - %2")
                          .arg(error)
                          .arg(m_serialPort->errorString());
        
        addError(2008 + error, errorMsg);
        
        // 如果是严重错误，可能需要断开连接
        if (error == QSerialPort::ResourceError || 
            error == QSerialPort::DeviceNotFoundError ||
            error == QSerialPort::PermissionError) {
            
            disconnectFromDevice();
            emit connectionFailed(errorMsg);
        }
    }
}

QList<QSerialPortInfo> QLinkSerialCommunicator::getAvailablePorts() const
{
    return QSerialPortInfo::availablePorts();
}

bool QLinkSerialCommunicator::setPort(const QString& portName)
{
    if (m_serialPort) {
        m_serialPort->setPortName(portName);
        return true;
    }
    return false;
}

bool QLinkSerialCommunicator::setBaudRate(int baudRate)
{
    if (m_serialPort) {
        return m_serialPort->setBaudRate(baudRate);
    }
    return false;
}

bool QLinkSerialCommunicator::setDataBits(QSerialPort::DataBits dataBits)
{
    if (m_serialPort) {
        return m_serialPort->setDataBits(dataBits);
    }
    return false;
}

bool QLinkSerialCommunicator::setParity(QSerialPort::Parity parity)
{
    if (m_serialPort) {
        return m_serialPort->setParity(parity);
    }
    return false;
}

bool QLinkSerialCommunicator::setStopBits(QSerialPort::StopBits stopBits)
{
    if (m_serialPort) {
        return m_serialPort->setStopBits(stopBits);
    }
    return false;
}

bool QLinkSerialCommunicator::setFlowControl(QSerialPort::FlowControl flowControl)
{
    if (m_serialPort) {
        return m_serialPort->setFlowControl(flowControl);
    }
    return false;
}