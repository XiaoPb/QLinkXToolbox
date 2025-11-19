#ifndef QLINKCOMMUNICATIONMANAGER_H
#define QLINKCOMMUNICATIONMANAGER_H

#include "QLinkCommunicationInterface.h"
#include "QLinkSharedTypes.h"
#include <QObject>
#include <QMap>
#include <QSharedPointer>
#include <QList>

class QLinkCommunicationManager : public QObject
{
    Q_OBJECT

public:
    explicit QLinkCommunicationManager(QObject* parent = nullptr);
    ~QLinkCommunicationManager();

    // 通信器管理
    bool registerCommunicator(const QString& communicatorId, 
                             QLinkSharedTypes::CommunicationType type,
                             QSharedPointer<QLinkCommunicationInterface> communicator);
    bool unregisterCommunicator(const QString& communicatorId);
    QSharedPointer<QLinkCommunicationInterface> getCommunicator(const QString& communicatorId);
    QList<QString> getAvailableCommunicators() const;

    // 连接管理
    bool connectToDevice(const QString& communicatorId, 
                        const QLinkSharedTypes::CommunicationConfig& config);
    bool disconnectFromDevice(const QString& communicatorId);
    bool isConnected(const QString& communicatorId) const;

    // 数据传输
    bool sendData(const QString& communicatorId, const QByteArray& data);
    QByteArray receiveData(const QString& communicatorId);

    // 设备发现
    QList<QLinkSharedTypes::DeviceInfo> discoverDevices(const QString& communicatorId);

    // 状态查询
    QLinkSharedTypes::CommunicationStatus getStatus(const QString& communicatorId) const;
    QList<QLinkSharedTypes::CommunicationError> getErrors(const QString& communicatorId) const;

    // 批量操作
    bool connectAll(const QList<QString>& communicatorIds);
    bool disconnectAll();
    void clearAllErrors();

    // 高级管理功能
    void startAllCommunicators();
    void stopAllCommunicators();
    void restartCommunicator(const QString& communicatorId);

    // 工具函数
    QString generateCommunicatorId(QLinkSharedTypes::CommunicationType type) const;

signals:
    // 通信器管理信号
    void communicatorRegistered(const QString& communicatorId);
    void communicatorUnregistered(const QString& communicatorId);

    // 连接状态信号
    void connectionEstablished(const QString& communicatorId);
    void connectionLost(const QString& communicatorId);
    void connectionFailed(const QString& communicatorId, const QString& error);

    // 数据传输信号
    void dataReceived(const QString& communicatorId, const QByteArray& data);

    // 错误信号
    void errorOccurred(const QString& communicatorId, const QLinkSharedTypes::CommunicationError& error);

private slots:
    void onCommunicatorDataReceived(const QByteArray& data);
    void onCommunicatorConnectionEstablished();
    void onCommunicatorConnectionLost();
    void onCommunicatorConnectionFailed(const QString& error);
    void onCommunicatorErrorOccurred(const QLinkSharedTypes::CommunicationError& error);

private:
    void connectCommunicatorSignals(const QString& communicatorId, 
                                   QSharedPointer<QLinkCommunicationInterface> communicator);
    void disconnectCommunicatorSignals(const QString& communicatorId, 
                                      QSharedPointer<QLinkCommunicationInterface> communicator);

private:
    QMap<QString, QSharedPointer<QLinkCommunicationInterface>> m_communicators;
    QMap<QString, QLinkSharedTypes::CommunicationType> m_communicatorTypes;
};

#endif // QLINKCOMMUNICATIONMANAGER_H