#ifndef QLINKCOMMUNICATIONFACTORY_H
#define QLINKCOMMUNICATIONFACTORY_H

#include "QLinkCommunicationInterface.h"
#include "QLinkSharedTypes.h"
#include <QObject>
#include <QMap>
#include <QSharedPointer>

class QLinkCommunicationFactory : public QObject
{
    Q_OBJECT

public:
    static QLinkCommunicationFactory& instance();

    // 通信器创建
    QSharedPointer<QLinkCommunicationInterface> createCommunicator(QLinkSharedTypes::CommunicationType type);
    QSharedPointer<QLinkCommunicationInterface> createCommunicator(const QString& communicatorType);
    
    // 通信器管理
    bool registerCommunicator(const QString& communicatorId, QSharedPointer<QLinkCommunicationInterface> communicator);
    bool unregisterCommunicator(const QString& communicatorId);
    QSharedPointer<QLinkCommunicationInterface> getCommunicator(const QString& communicatorId);
    QList<QString> getAvailableCommunicators() const;
    
    // 类型支持查询
    QList<QLinkSharedTypes::CommunicationType> getSupportedTypes() const;
    bool isTypeSupported(QLinkSharedTypes::CommunicationType type) const;
    QString getTypeName(QLinkSharedTypes::CommunicationType type) const;
    
    // 默认配置
    QLinkSharedTypes::CommunicationConfig getDefaultConfig(QLinkSharedTypes::CommunicationType type) const;

private:
    QLinkCommunicationFactory(QObject* parent = nullptr);
    ~QLinkCommunicationFactory();
    
    void initializeSupportedTypes();
    QLinkSharedTypes::CommunicationConfig createDefaultSerialConfig() const;
    QLinkSharedTypes::CommunicationConfig createDefaultTCPConfig() const;
    QLinkSharedTypes::CommunicationConfig createDefaultUDPConfig() const;
    QLinkSharedTypes::CommunicationConfig createDefaultBluetoothConfig() const;

private:
    QMap<QString, QSharedPointer<QLinkCommunicationInterface>> m_communicators;
    QMap<QLinkSharedTypes::CommunicationType, QString> m_typeNames;
    QList<QLinkSharedTypes::CommunicationType> m_supportedTypes;
};

#endif // QLINKCOMMUNICATIONFACTORY_H