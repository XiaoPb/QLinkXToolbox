#include "QLinkBluetoothScanner.h"
#include <QDebug>
#include <QBluetoothAddress>

QLinkBluetoothScanner::QLinkBluetoothScanner(QObject* parent)
    : QObject(parent)
    , m_discoveryAgent(nullptr)
    , m_localDevice(nullptr)
    , m_serviceAgent(nullptr)
    , m_scanTimer(nullptr)
    , m_isScanning(false)
{
    qDebug() << "QLinkBluetoothScanner created";
    initializeScanner();
}

QLinkBluetoothScanner::~QLinkBluetoothScanner()
{
    qDebug() << "QLinkBluetoothScanner destroyed";
    cleanupScanner();
}

void QLinkBluetoothScanner::initializeScanner()
{
    m_discoveryAgent = new QBluetoothDeviceDiscoveryAgent(this);
    m_localDevice = new QBluetoothLocalDevice(this);
    m_serviceAgent = new QBluetoothServiceDiscoveryAgent(this);
    m_scanTimer = new QTimer(this);
    
    // 连接信号槽
    connect(m_discoveryAgent, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered,
            this, &QLinkBluetoothScanner::onDeviceDiscovered);
    connect(m_discoveryAgent, &QBluetoothDeviceDiscoveryAgent::finished,
            this, &QLinkBluetoothScanner::onDiscoveryFinished);
    connect(m_discoveryAgent, &QBluetoothDeviceDiscoveryAgent::errorOccurred,
            this, &QLinkBluetoothScanner::onDiscoveryError);
    
    connect(m_serviceAgent, &QBluetoothServiceDiscoveryAgent::serviceDiscovered,
            this, &QLinkBluetoothScanner::onServiceDiscovered);
    connect(m_serviceAgent, &QBluetoothServiceDiscoveryAgent::finished,
            this, &QLinkBluetoothScanner::onServiceDiscoveryFinished);
    
    connect(m_localDevice, &QBluetoothLocalDevice::hostModeStateChanged,
            this, &QLinkBluetoothScanner::onHostModeChanged);
    
    connect(m_scanTimer, &QTimer::timeout,
            this, &QLinkBluetoothScanner::onScanTimeout);
    
    // 初始化蓝牙状态
    updateBluetoothStatus();
}

void QLinkBluetoothScanner::cleanupScanner()
{
    if (m_discoveryAgent) {
        m_discoveryAgent->stop();
        m_discoveryAgent->deleteLater();
        m_discoveryAgent = nullptr;
    }
    
    if (m_serviceAgent) {
        m_serviceAgent->stop();
        m_serviceAgent->deleteLater();
        m_serviceAgent = nullptr;
    }
    
    if (m_scanTimer) {
        m_scanTimer->stop();
        m_scanTimer->deleteLater();
        m_scanTimer = nullptr;
    }
}

bool QLinkBluetoothScanner::startScan(int timeoutMs)
{
    if (!isBluetoothAvailable()) {
        qWarning() << "Bluetooth is not available";
        emit scanError("Bluetooth is not available");
        return false;
    }
    
    if (m_isScanning) {
        qWarning() << "Scan already in progress";
        return false;
    }
    
    m_discoveredDevices.clear();
    m_isScanning = true;
    
    // 设置扫描超时
    if (timeoutMs > 0) {
        m_scanTimer->setSingleShot(true);
        m_scanTimer->start(timeoutMs);
    }
    
    // 开始扫描
    m_discoveryAgent->start();
    
    qDebug() << "Bluetooth scan started with timeout:" << timeoutMs << "ms";
    emit scanStarted();
    
    return true;
}

void QLinkBluetoothScanner::stopScan()
{
    if (!m_isScanning) {
        return;
    }
    
    m_discoveryAgent->stop();
    m_scanTimer->stop();
    m_isScanning = false;
    
    qDebug() << "Bluetooth scan stopped";
    emit scanFinished(m_discoveredDevices);
}

bool QLinkBluetoothScanner::isScanning() const
{
    return m_isScanning;
}

QList<QLinkSharedTypes::DeviceInfo> QLinkBluetoothScanner::getDiscoveredDevices() const
{
    return m_discoveredDevices;
}

QList<QLinkSharedTypes::DeviceInfo> QLinkBluetoothScanner::getPairedDevices() const
{
    QList<QLinkSharedTypes::DeviceInfo> pairedDevices;
    
    QList<QBluetoothDeviceInfo> bluetoothPairedDevices = m_localDevice->pairedDevices();
    for (const QBluetoothDeviceInfo& device : bluetoothPairedDevices) {
        pairedDevices.append(bluetoothDeviceToDeviceInfo(device));
    }
    
    return pairedDevices;
}

bool QLinkBluetoothScanner::pairDevice(const QString& deviceAddress)
{
    QBluetoothAddress address(deviceAddress);
    if (address.isNull()) {
        qWarning() << "Invalid device address:" << deviceAddress;
        return false;
    }
    
    m_localDevice->requestPairing(address, QBluetoothLocalDevice::Paired);
    qDebug() << "Pairing requested for device:" << deviceAddress;
    return true;
}

bool QLinkBluetoothScanner::unpairDevice(const QString& deviceAddress)
{
    QBluetoothAddress address(deviceAddress);
    if (address.isNull()) {
        qWarning() << "Invalid device address:" << deviceAddress;
        return false;
    }
    
    m_localDevice->requestPairing(address, QBluetoothLocalDevice::Unpaired);
    qDebug() << "Unpairing requested for device:" << deviceAddress;
    return true;
}

QString QLinkBluetoothScanner::getLocalDeviceName() const
{
    return m_localDevice->name();
}

bool QLinkBluetoothScanner::isBluetoothAvailable() const
{
    return m_localDevice->isValid() && m_localDevice->hostMode() != QBluetoothLocalDevice::HostPoweredOff;
}

void QLinkBluetoothScanner::discoverServices(const QString& deviceAddress)
{
    QBluetoothAddress address(deviceAddress);
    if (address.isNull()) {
        qWarning() << "Invalid device address for service discovery:" << deviceAddress;
        return;
    }
    
    m_discoveredServices.clear();
    m_serviceAgent->setRemoteAddress(address);
    m_serviceAgent->start(QBluetoothServiceDiscoveryAgent::FullDiscovery);
    
    qDebug() << "Service discovery started for device:" << deviceAddress;
}

QList<QBluetoothServiceInfo> QLinkBluetoothScanner::getDiscoveredServices() const
{
    return m_discoveredServices;
}

void QLinkBluetoothScanner::onScanTimeout()
{
    qDebug() << "Bluetooth scan timeout";
    stopScan();
}

void QLinkBluetoothScanner::onDeviceDiscovered(const QBluetoothDeviceInfo& device)
{
    QLinkSharedTypes::DeviceInfo deviceInfo = bluetoothDeviceToDeviceInfo(device);
    
    // 检查是否已存在
    bool exists = false;
    for (const QLinkSharedTypes::DeviceInfo& existingDevice : m_discoveredDevices) {
        if (existingDevice.deviceAddress == deviceInfo.deviceAddress) {
            exists = true;
            break;
        }
    }
    
    if (!exists) {
        m_discoveredDevices.append(deviceInfo);
        qDebug() << "Bluetooth device discovered:" << deviceInfo.deviceName << deviceInfo.deviceAddress;
        emit deviceDiscovered(deviceInfo);
    }
}

void QLinkBluetoothScanner::onDiscoveryFinished()
{
    qDebug() << "Bluetooth device discovery finished";
    stopScan();
}

void QLinkBluetoothScanner::onDiscoveryError(QBluetoothDeviceDiscoveryAgent::Error error)
{
    QString errorString;
    switch (error) {
    case QBluetoothDeviceDiscoveryAgent::NoError:
        errorString = "No error";
        break;
    case QBluetoothDeviceDiscoveryAgent::InputOutputError:
        errorString = "I/O error";
        break;
    case QBluetoothDeviceDiscoveryAgent::PoweredOffError:
        errorString = "Bluetooth powered off";
        break;
    case QBluetoothDeviceDiscoveryAgent::InvalidBluetoothAdapterError:
        errorString = "Invalid Bluetooth adapter";
        break;
    case QBluetoothDeviceDiscoveryAgent::UnsupportedPlatformError:
        errorString = "Unsupported platform";
        break;
    case QBluetoothDeviceDiscoveryAgent::UnsupportedDiscoveryMethod:
        errorString = "Unsupported discovery method";
        break;
    default:
        errorString = "Unknown error";
        break;
    }
    
    qWarning() << "Bluetooth discovery error:" << errorString;
    emit scanError(errorString);
    stopScan();
}

void QLinkBluetoothScanner::onServiceDiscovered(const QBluetoothServiceInfo& service)
{
    m_discoveredServices.append(service);
    qDebug() << "Bluetooth service discovered:" << service.serviceName() << service.serviceUuid().toString();
    emit serviceDiscovered(service);
}

void QLinkBluetoothScanner::onServiceDiscoveryFinished()
{
    qDebug() << "Bluetooth service discovery finished";
}

void QLinkBluetoothScanner::onHostModeChanged(QBluetoothLocalDevice::HostMode mode)
{
    qDebug() << "Bluetooth host mode changed:" << mode;
    updateBluetoothStatus();
}

QLinkSharedTypes::DeviceInfo QLinkBluetoothScanner::bluetoothDeviceToDeviceInfo(const QBluetoothDeviceInfo& device) const
{
    QLinkSharedTypes::DeviceInfo deviceInfo;
    deviceInfo.deviceName = device.name();
    deviceInfo.deviceAddress = device.address().toString();
    deviceInfo.deviceType = QLinkSharedTypes::DeviceType::Bluetooth;
    deviceInfo.isConnected = false;
    deviceInfo.rssi = device.rssi();
    
    // 设置设备类别
    switch (device.majorDeviceClass()) {
    case QBluetoothDeviceInfo::ComputerDevice:
        deviceInfo.deviceClass = "Computer";
        break;
    case QBluetoothDeviceInfo::PhoneDevice:
        deviceInfo.deviceClass = "Phone";
        break;
    case QBluetoothDeviceInfo::AudioVideoDevice:
        deviceInfo.deviceClass = "Audio/Video";
        break;
    case QBluetoothDeviceInfo::PeripheralDevice:
        deviceInfo.deviceClass = "Peripheral";
        break;
    case QBluetoothDeviceInfo::ImagingDevice:
        deviceInfo.deviceClass = "Imaging";
        break;
    case QBluetoothDeviceInfo::WearableDevice:
        deviceInfo.deviceClass = "Wearable";
        break;
    case QBluetoothDeviceInfo::ToyDevice:
        deviceInfo.deviceClass = "Toy";
        break;
    default:
        deviceInfo.deviceClass = "Unknown";
        break;
    }
    
    return deviceInfo;
}

void QLinkBluetoothScanner::updateBluetoothStatus()
{
    bool available = isBluetoothAvailable();
    qDebug() << "Bluetooth status updated:" << (available ? "Available" : "Unavailable");
    emit bluetoothStatusChanged(available);
}