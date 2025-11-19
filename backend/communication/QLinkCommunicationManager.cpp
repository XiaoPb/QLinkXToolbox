#include "QLinkCommunicationManager.h"
#include <QDebug>
#include <QPointer>

QLinkCommunicationManager::QLinkCommunicationManager(QObject* parent)
    : QObject(parent)
{
    qDebug() << "QLinkCommunicationManager created";
}

QLinkCommunicationManager::~QLinkCommunicationManager()
{
    // 清理所有通信器
    for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
        disconnectCommunicatorSignals(it.key(), it.value());
    }
    m_communicators.clear();
    m_communicatorTypes.clear();
    
    qDebug() << "QLinkCommunicationManager destroyed";
}

bool QLinkCommunicationManager::registerCommunicator(const QString& communicatorId, 
                                                    QLinkSharedTypes::CommunicationType type,
                                                    QSharedPointer<QLinkCommunicationInterface> communicator)
{
    if (!communicator) {
        qWarning() << "Cannot register null communicator";
        return false;
    }
    
    if (m_communicators.contains(communicatorId)) {
        qWarning() << "Communicator already registered:" << communicatorId;
        return false;
    }
    
    m_communicators[communicatorId] = communicator;
    m_communicatorTypes[communicatorId] = type;
    
    connectCommunicatorSignals(communicatorId, communicator);
    
    qDebug() << "Communicator registered:" << communicatorId << "Type:" << type;
    emit communicatorRegistered(communicatorId);
    
    return true;
}

bool QLinkCommunicationManager::unregisterCommunicator(const QString& communicatorId)
{
    if (!m_communicators.contains(communicatorId)) {
        qWarning() << "Communicator not found:" << communicatorId;
        return false;
    }
    
    QSharedPointer<QLinkCommunicationInterface> communicator = m_communicators[communicatorId];
    disconnectCommunicatorSignals(communicatorId, communicator);
    
    m_communicators.remove(communicatorId);
    m_communicatorTypes.remove(communicatorId);
    
    qDebug() << "Communicator unregistered:" << communicatorId;
    emit communicatorUnregistered(communicatorId);
    
    return true;
}

QSharedPointer<QLinkCommunicationInterface> QLinkCommunicationManager::getCommunicator(const QString& communicatorId)
{
    return m_communicators.value(communicatorId, nullptr);
}

QList<QString> QLinkCommunicationManager::getAvailableCommunicators() const
{
    return m_communicators.keys();
}

bool QLinkCommunicationManager::connectToDevice(const QString& communicatorId, 
                                                const QLinkSharedTypes::CommunicationConfig& config)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (!communicator) {
        qWarning() << "Communicator not found:" << communicatorId;
        return false;
    }
    
    return communicator->connectToDevice(config);
}

bool QLinkCommunicationManager::disconnectFromDevice(const QString& communicatorId)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (!communicator) {
        qWarning() << "Communicator not found:" << communicatorId;
        return false;
    }
    
    return communicator->disconnectFromDevice();
}

bool QLinkCommunicationManager::sendData(const QString& communicatorId, const QByteArray& data)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (!communicator) {
        qWarning() << "Communicator not found:" << communicatorId;
        return false;
    }
    
    return communicator->sendData(data);
}

QByteArray QLinkCommunicationManager::receiveData(const QString& communicatorId)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (!communicator) {
        qWarning() << "Communicator not found:" << communicatorId;
        return QByteArray();
    }
    
    return communicator->receiveData();
}

QList<QLinkSharedTypes::DeviceInfo> QLinkCommunicationManager::discoverDevices(const QString& communicatorId)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (!communicator) {
        qWarning() << "Communicator not found:" << communicatorId;
        return QList<QLinkSharedTypes::DeviceInfo>();
    }
    
    return communicator->discoverDevices();
}

bool QLinkCommunicationManager::isConnected(const QString& communicatorId) const
{
    QSharedPointer<QLinkCommunicationInterface> communicator = m_communicators.value(communicatorId, nullptr);
    if (!communicator) {
        return false;
    }
    
    return communicator->isConnected();
}

QLinkSharedTypes::CommunicationStatus QLinkCommunicationManager::getStatus(const QString& communicatorId) const
{
    QSharedPointer<QLinkCommunicationInterface> communicator = m_communicators.value(communicatorId, nullptr);
    if (!communicator) {
        return QLinkSharedTypes::DISCONNECTED;
    }
    
    return communicator->getStatus();
}

QList<QLinkSharedTypes::CommunicationError> QLinkCommunicationManager::getErrors(const QString& communicatorId) const
{
    QSharedPointer<QLinkCommunicationInterface> communicator = m_communicators.value(communicatorId, nullptr);
    if (!communicator) {
        return QList<QLinkSharedTypes::CommunicationError>();
    }
    
    return communicator->getErrors();
}

bool QLinkCommunicationManager::connectAll(const QList<QString>& communicatorIds)
{
    bool success = true;
    for (const QString& communicatorId : communicatorIds) {
        QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
        if (communicator) {
            QLinkSharedTypes::CommunicationConfig config = communicator->getConfig();
            if (!communicator->connectToDevice(config)) {
                success = false;
                qWarning() << "Failed to connect communicator:" << communicatorId;
            }
        }
    }
    return success;
}

bool QLinkCommunicationManager::disconnectAll()
{
    bool success = true;
    for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
        if (!it.value()->disconnectFromDevice()) {
            success = false;
            qWarning() << "Failed to disconnect communicator:" << it.key();
        }
    }
    return success;
}

void QLinkCommunicationManager::clearAllErrors()
{
    for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
        it.value()->clearErrors();
    }
}

void QLinkCommunicationManager::startAllCommunicators()
{
    for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
        QSharedPointer<QLinkCommunicationInterface> communicator = it.value();
        if (communicator) {
            QLinkSharedTypes::CommunicationConfig config = communicator->getConfig();
            communicator->connectToDevice(config);
        }
    }
}

void QLinkCommunicationManager::stopAllCommunicators()
{
    disconnectAll();
}

void QLinkCommunicationManager::restartCommunicator(const QString& communicatorId)
{
    QSharedPointer<QLinkCommunicationInterface> communicator = getCommunicator(communicatorId);
    if (communicator) {
        communicator->disconnectFromDevice();
        QLinkSharedTypes::CommunicationConfig config = communicator->getConfig();
        communicator->connectToDevice(config);
    }
}

void QLinkCommunicationManager::connectCommunicatorSignals(const QString& communicatorId, 
                                                          QSharedPointer<QLinkCommunicationInterface> communicator)
{
    if (!communicator) {
        return;
    }
    
    connect(communicator.data(), &QLinkCommunicationInterface::dataReceived,
            this, &QLinkCommunicationManager::onCommunicatorDataReceived);
    connect(communicator.data(), &QLinkCommunicationInterface::connectionEstablished,
            this, &QLinkCommunicationManager::onCommunicatorConnectionEstablished);
    connect(communicator.data(), &QLinkCommunicationInterface::connectionLost,
            this, &QLinkCommunicationManager::onCommunicatorConnectionLost);
    connect(communicator.data(), &QLinkCommunicationInterface::connectionFailed,
            this, &QLinkCommunicationManager::onCommunicatorConnectionFailed);
    connect(communicator.data(), &QLinkCommunicationInterface::errorOccurred,
            this, &QLinkCommunicationManager::onCommunicatorErrorOccurred);
}

void QLinkCommunicationManager::disconnectCommunicatorSignals(const QString& communicatorId, 
                                                             QSharedPointer<QLinkCommunicationInterface> communicator)
{
    if (!communicator) {
        return;
    }
    
    disconnect(communicator.data(), &QLinkCommunicationInterface::dataReceived,
               this, &QLinkCommunicationManager::onCommunicatorDataReceived);
    disconnect(communicator.data(), &QLinkCommunicationInterface::connectionEstablished,
               this, &QLinkCommunicationManager::onCommunicatorConnectionEstablished);
    disconnect(communicator.data(), &QLinkCommunicationInterface::connectionLost,
               this, &QLinkCommunicationManager::onCommunicatorConnectionLost);
    disconnect(communicator.data(), &QLinkCommunicationInterface::connectionFailed,
               this, &QLinkCommunicationManager::onCommunicatorConnectionFailed);
    disconnect(communicator.data(), &QLinkCommunicationInterface::errorOccurred,
               this, &QLinkCommunicationManager::onCommunicatorErrorOccurred);
}

QString QLinkCommunicationManager::generateCommunicatorId(QLinkSharedTypes::CommunicationType type) const
{
    QString baseId;
    switch (type) {
    case QLinkSharedTypes::SERIAL:
        baseId = "SerialCommunicator";
        break;
    case QLinkSharedTypes::TCP:
        baseId = "TCPCommunicator";
        break;
    case QLinkSharedTypes::UDP:
        baseId = "UDPCommunicator";
        break;
    case QLinkSharedTypes::BLUETOOTH:
        baseId = "BluetoothCommunicator";
        break;
    default:
        baseId = "GenericCommunicator";
        break;
    }
    
    // 生成唯一ID
    int counter = 1;
    QString communicatorId = baseId;
    while (m_communicators.contains(communicatorId)) {
        communicatorId = QString("%1_%2").arg(baseId).arg(counter++);
    }
    
    return communicatorId;
}

void QLinkCommunicationManager::onCommunicatorDataReceived(const QByteArray& data)
{
    QLinkCommunicationInterface* communicator = qobject_cast<QLinkCommunicationInterface*>(sender());
    if (communicator) {
        // 找到对应的通信器ID
        QString communicatorId;
        for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
            if (it.value().data() == communicator) {
                communicatorId = it.key();
                break;
            }
        }
        
        if (!communicatorId.isEmpty()) {
            emit dataReceived(communicatorId, data);
        }
    }
}

void QLinkCommunicationManager::onCommunicatorConnectionEstablished()
{
    QLinkCommunicationInterface* communicator = qobject_cast<QLinkCommunicationInterface*>(sender());
    if (communicator) {
        // 找到对应的通信器ID
        QString communicatorId;
        for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
            if (it.value().data() == communicator) {
                communicatorId = it.key();
                break;
            }
        }
        
        if (!communicatorId.isEmpty()) {
            emit connectionEstablished(communicatorId);
        }
    }
}

void QLinkCommunicationManager::onCommunicatorConnectionLost()
{
    QLinkCommunicationInterface* communicator = qobject_cast<QLinkCommunicationInterface*>(sender());
    if (communicator) {
        // 找到对应的通信器ID
        QString communicatorId;
        for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
            if (it.value().data() == communicator) {
                communicatorId = it.key();
                break;
            }
        }
        
        if (!communicatorId.isEmpty()) {
            emit connectionLost(communicatorId);
        }
    }
}

void QLinkCommunicationManager::onCommunicatorConnectionFailed(const QString& error)
{
    QLinkCommunicationInterface* communicator = qobject_cast<QLinkCommunicationInterface*>(sender());
    if (communicator) {
        // 找到对应的通信器ID
        QString communicatorId;
        for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
            if (it.value().data() == communicator) {
                communicatorId = it.key();
                break;
            }
        }
        
        if (!communicatorId.isEmpty()) {
            emit connectionFailed(communicatorId, error);
        }
    }
}

void QLinkCommunicationManager::onCommunicatorErrorOccurred(const QLinkSharedTypes::CommunicationError& error)
{
    QLinkCommunicationInterface* communicator = qobject_cast<QLinkCommunicationInterface*>(sender());
    if (communicator) {
        // 找到对应的通信器ID
        QString communicatorId;
        for (auto it = m_communicators.begin(); it != m_communicators.end(); ++it) {
            if (it.value().data() == communicator) {
                communicatorId = it.key();
                break;
            }
        }
        
        if (!communicatorId.isEmpty()) {
            emit errorOccurred(communicatorId, error);
        }
    }
}