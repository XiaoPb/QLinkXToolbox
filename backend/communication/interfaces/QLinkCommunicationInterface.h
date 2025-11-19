#pragma once

#ifndef QLINKCOMMUNICATIONINTERFACE_H
#define QLINKCOMMUNICATIONINTERFACE_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QList>
#include <QMap>
#include <QTimer>
#include <QMutex>
#include "QLinkICommunication.h"

class QLinkCommunicationInterface : public QLinkICommunication
{
    Q_OBJECT

public:
    explicit QLinkCommunicationInterface(const QString& name, const QString& description, QObject* parent = nullptr);
    virtual ~QLinkCommunicationInterface();

    // 基本接口方法实现
    QString getName() const override;
    QString getDescription() const override;
    int getVersion() const override;
    QLinkSharedTypes::CommunicationStatus getStatus() const override;
    
    // 连接控制实现
    bool connectToDevice(const QLinkSharedTypes::CommunicationConfig& config) override;
    bool disconnectFromDevice() override;
    bool isConnected() const override;
    
    // 数据传输实现
    bool sendData(const QByteArray& data) override;
    QByteArray receiveData() override;
    bool sendPacket(const QLinkSharedTypes::DataPacket& packet) override;
    QLinkSharedTypes::DataPacket receivePacket() override;
    
    // 设备管理实现
    QList<QLinkSharedTypes::DeviceInfo> discoverDevices() override;
    bool setCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) override;
    QLinkSharedTypes::DeviceInfo getCurrentDevice() const override;
    
    // 配置管理实现
    QLinkSharedTypes::CommunicationConfig getConfig() const override;
    bool setConfig(const QLinkSharedTypes::CommunicationConfig& config) override;
    bool validateConfig(const QLinkSharedTypes::CommunicationConfig& config) const override;
    
    // 错误处理实现
    QString getLastError() const override;
    int getLastErrorCode() const override;
    void clearErrors() override;
    
    // 统计信息实现
    QLinkSharedTypes::CommunicationStats getStatistics() const override;
    void resetStatistics() override;

protected:
    // 子类需要实现的抽象方法
    virtual bool doConnect(const QLinkSharedTypes::CommunicationConfig& config) = 0;
    virtual bool doDisconnect() = 0;
    virtual bool doSendData(const QByteArray& data) = 0;
    virtual QByteArray doReceiveData() = 0;
    virtual QList<QLinkSharedTypes::DeviceInfo> doDiscoverDevices() = 0;
    virtual bool doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) = 0;
    
    // 保护方法供子类使用
    void setStatus(QLinkSharedTypes::CommunicationStatus status);
    void addError(int errorCode, const QString& errorMessage);
    void addWarning(const QString& warningMessage);
    void updateStatistics(qint64 bytesSent = 0, qint64 bytesReceived = 0);
    void startHeartbeatTimer();
    void stopHeartbeatTimer();

private slots:
    void onHeartbeatTimeout();
    void onDataAvailable();

private:
    QString m_name;
    QString m_description;
    int m_version;
    
    QLinkSharedTypes::CommunicationStatus m_status;
    QLinkSharedTypes::CommunicationConfig m_config;
    QLinkSharedTypes::DeviceInfo m_currentDevice;
    QLinkSharedTypes::CommunicationStats m_stats;
    
    QList<QLinkSharedTypes::ErrorInfo> m_errors;
    QList<QString> m_warnings;
    
    QTimer* m_heartbeatTimer;
    QMutex m_mutex;
    
    void initialize();
    void cleanup();
};

#endif // QLINKCOMMUNICATIONINTERFACE_H