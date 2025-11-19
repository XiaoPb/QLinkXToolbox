#include "QLinkCommunicationFactory.h"
#include "implementations/serial/QLinkSerialCommunicator.h"
#include "implementations/tcp/QLinkTCPCommunicator.h"
#include <QDebug>

QLinkCommunicationFactory& QLinkCommunicationFactory::instance()
{
    static QLinkCommunicationFactory instance;
    return instance;
}

QLinkCommunicationFactory::QLinkCommunicationFactory(QObject* parent)
    : QObject(parent)
{
    initializeSupportedTypes();
    qDebug() << "QLinkCommunicationFactory created";
}

QLinkCommunicationFactory::~QLinkCommunicationFactory()
{
    m_communicators.clear();
    qDebug() << "QLinkCommunicationFactory destroyed";
}

QSharedPointer<QLinkCommunicationInterface> QLinkCommunicationFactory::createCommunicator(QLinkSharedTypes::CommunicationType type)
{
    QSharedPointer<QLinkCommunicationInterface> communicator;
    
    switch (type) {
    case QLinkSharedTypes::SERIAL:
        communicator = QSharedPointer<QLinkCommunicationInterface>(new QLinkSerialCommunicator());
        qDebug() << "Created serial communicator";
        break;
    case QLinkSharedTypes::TCP:
        communicator = QSharedPointer<QLinkCommunicationInterface>(new QLinkTCPCommunicator());
        qDebug() << "Created TCP communicator";
        break;
    case QLinkSharedTypes::UDP:
        // UDP通信器暂未实现，返回nullptr
        qWarning() << "UDP communicator not implemented yet";
        break;
    case QLinkSharedTypes::BLUETOOTH:
        // 蓝牙通信器暂未实现，返回nullptr
        qWarning() << "Bluetooth communicator not implemented yet";
        break;
    default:
        qWarning() << "Unknown communication type:" << type;
        break;
    }
    
    return communicator;
}

QSharedPointer<QLinkCommunicationInterface> QLinkCommunicationFactory::createCommunicator(const QString& communicatorType)
{
    QLinkSharedTypes::CommunicationType type = QLinkSharedTypes::UNKNOWN;
    
    if (communicatorType.compare("serial", Qt::CaseInsensitive) == 0) {
        type = QLinkSharedTypes::SERIAL;
    } else if (communicatorType.compare("tcp", Qt::CaseInsensitive) == 0 || 
               communicatorType.compare("tcp/ip", Qt::CaseInsensitive) == 0) {
        type = QLinkSharedTypes::TCP;
    } else if (communicatorType.compare("udp", Qt::CaseInsensitive) == 0) {
        type = QLinkSharedTypes::UDP;
    } else if (communicatorType.compare("bluetooth", Qt::CaseInsensitive) == 0 || 
               communicatorType.compare("bt", Qt::CaseInsensitive) == 0) {
        type = QLinkSharedTypes::BLUETOOTH;
    }
    
    return createCommunicator(type);
}

bool QLinkCommunicationFactory::registerCommunicator(const QString& communicatorId, QSharedPointer<QLinkCommunicationInterface> communicator)
{
    if (communicatorId.isEmpty() || !communicator) {
        qWarning() << "Invalid communicator ID or communicator object";
        return false;
    }
    
    if (m_communicators.contains(communicatorId)) {
        qWarning() << "Communicator already registered:" << communicatorId;
        return false;
    }
    
    m_communicators[communicatorId] = communicator;
    qDebug() << "Communicator registered:" << communicatorId;
    
    return true;
}

bool QLinkCommunicationFactory::unregisterCommunicator(const QString& communicatorId)
{
    if (!m_communicators.contains(communicatorId)) {
        qWarning() << "Communicator not found:" << communicatorId;
        return false;
    }
    
    m_communicators.remove(communicatorId);
    qDebug() << "Communicator unregistered:" << communicatorId;
    
    return true;
}

QSharedPointer<QLinkCommunicationInterface> QLinkCommunicationFactory::getCommunicator(const QString& communicatorId)
{
    return m_communicators.value(communicatorId, nullptr);
}

QList<QString> QLinkCommunicationFactory::getAvailableCommunicators() const
{
    return m_communicators.keys();
}

QList<QLinkSharedTypes::CommunicationType> QLinkCommunicationFactory::getSupportedTypes() const
{
    return m_supportedTypes;
}

bool QLinkCommunicationFactory::isTypeSupported(QLinkSharedTypes::CommunicationType type) const
{
    return m_supportedTypes.contains(type);
}

QString QLinkCommunicationFactory::getTypeName(QLinkSharedTypes::CommunicationType type) const
{
    return m_typeNames.value(type, "Unknown");
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationFactory::getDefaultConfig(QLinkSharedTypes::CommunicationType type) const
{
    QLinkSharedTypes::CommunicationConfig config;
    config.type = type;
    
    switch (type) {
    case QLinkSharedTypes::SERIAL:
        config = createDefaultSerialConfig();
        break;
    case QLinkSharedTypes::TCP:
        config = createDefaultTCPConfig();
        break;
    case QLinkSharedTypes::UDP:
        config = createDefaultUDPConfig();
        break;
    case QLinkSharedTypes::BLUETOOTH:
        config = createDefaultBluetoothConfig();
        break;
    default:
        qWarning() << "No default config for type:" << type;
        break;
    }
    
    return config;
}

void QLinkCommunicationFactory::initializeSupportedTypes()
{
    // 初始化支持的类型列表
    m_supportedTypes.clear();
    m_supportedTypes << QLinkSharedTypes::SERIAL;
    m_supportedTypes << QLinkSharedTypes::TCP;
    // UDP和蓝牙暂不支持
    // m_supportedTypes << QLinkSharedTypes::UDP;
    // m_supportedTypes << QLinkSharedTypes::BLUETOOTH;
    
    // 初始化类型名称映射
    m_typeNames.clear();
    m_typeNames[QLinkSharedTypes::SERIAL] = "Serial";
    m_typeNames[QLinkSharedTypes::TCP] = "TCP/IP";
    m_typeNames[QLinkSharedTypes::UDP] = "UDP";
    m_typeNames[QLinkSharedTypes::BLUETOOTH] = "Bluetooth";
    m_typeNames[QLinkSharedTypes::UNKNOWN] = "Unknown";
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationFactory::createDefaultSerialConfig() const
{
    QLinkSharedTypes::CommunicationConfig config;
    config.type = QLinkSharedTypes::SERIAL;
    config.portName = "COM1";
    config.baudRate = 9600;
    config.dataBits = 8;
    config.parity = 0; // NoParity
    config.stopBits = 1;
    config.flowControl = 0; // NoFlowControl
    config.timeout = 5000;
    
    return config;
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationFactory::createDefaultTCPConfig() const
{
    QLinkSharedTypes::CommunicationConfig config;
    config.type = QLinkSharedTypes::TCP;
    config.hostAddress = "127.0.0.1";
    config.port = 8080;
    config.tcpMode = QLinkSharedTypes::CLIENT;
    config.timeout = 10000;
    
    return config;
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationFactory::createDefaultUDPConfig() const
{
    QLinkSharedTypes::CommunicationConfig config;
    config.type = QLinkSharedTypes::UDP;
    config.hostAddress = "127.0.0.1";
    config.port = 8080;
    config.timeout = 5000;
    
    return config;
}

QLinkSharedTypes::CommunicationConfig QLinkCommunicationFactory::createDefaultBluetoothConfig() const
{
    QLinkSharedTypes::CommunicationConfig config;
    config.type = QLinkSharedTypes::BLUETOOTH;
    config.deviceAddress = "00:00:00:00:00:00";
    config.port = 1;
    config.timeout = 10000;
    
    return config;
}