#pragma once

#ifndef QLINKICOMMUNICATION_H
#define QLINKICOMMUNICATION_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QList>
#include "../../shared/types/QLinkSharedTypes.h"

class QLinkICommunication : public QObject
{
    Q_OBJECT

public:
    virtual ~QLinkICommunication() = default;

    // 基本接口方法
    virtual QString getName() const = 0;
    virtual QString getDescription() const = 0;
    virtual int getVersion() const = 0;
    virtual QLinkSharedTypes::CommunicationStatus getStatus() const = 0;
    
    // 连接控制
    virtual bool connectToDevice(const QLinkSharedTypes::CommunicationConfig& config) = 0;
    virtual bool disconnectFromDevice() = 0;
    virtual bool isConnected() const = 0;
    
    // 数据传输
    virtual bool sendData(const QByteArray& data) = 0;
    virtual QByteArray receiveData() = 0;
    virtual bool sendPacket(const QLinkSharedTypes::DataPacket& packet) = 0;
    virtual QLinkSharedTypes::DataPacket receivePacket() = 0;
    
    // 设备管理
    virtual QList<QLinkSharedTypes::DeviceInfo> discoverDevices() = 0;
    virtual bool setCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) = 0;
    virtual QLinkSharedTypes::DeviceInfo getCurrentDevice() const = 0;
    
    // 配置管理
    virtual QLinkSharedTypes::CommunicationConfig getConfig() const = 0;
    virtual bool setConfig(const QLinkSharedTypes::CommunicationConfig& config) = 0;
    virtual bool validateConfig(const QLinkSharedTypes::CommunicationConfig& config) const = 0;
    
    // 错误处理
    virtual QString getLastError() const = 0;
    virtual int getLastErrorCode() const = 0;
    virtual void clearErrors() = 0;
    
    // 统计信息
    virtual QLinkSharedTypes::CommunicationStats getStatistics() const = 0;
    virtual void resetStatistics() = 0;

signals:
    // 连接状态信号
    void statusChanged(QLinkSharedTypes::CommunicationStatus newStatus);
    void connected();
    void disconnected();
    void connectionFailed(const QString& errorMessage);
    
    // 数据传输信号
    void dataSent(const QByteArray& data);
    void dataReceived(const QByteArray& data);
    void packetSent(const QLinkSharedTypes::DataPacket& packet);
    void packetReceived(const QLinkSharedTypes::DataPacket& packet);
    
    // 设备发现信号
    void deviceDiscovered(const QLinkSharedTypes::DeviceInfo& device);
    void deviceListUpdated(const QList<QLinkSharedTypes::DeviceInfo>& devices);
    
    // 错误信号
    void errorOccurred(int errorCode, const QString& errorMessage);
    void warningOccurred(const QString& warningMessage);

protected:
    explicit QLinkICommunication(QObject* parent = nullptr) : QObject(parent) {}
    
    // 保护方法供子类使用
    void updateStatus(QLinkSharedTypes::CommunicationStatus newStatus);
    void addError(int errorCode, const QString& errorMessage);
    void addWarning(const QString& warningMessage);
    void updateStatistics(qint64 bytesSent = 0, qint64 bytesReceived = 0);
    
private:
    QLinkSharedTypes::CommunicationStatus m_status;
    QList<QLinkSharedTypes::ErrorInfo> m_errors;
    QList<QString> m_warnings;
    QLinkSharedTypes::CommunicationStats m_stats;
};

#endif // QLINKICOMMUNICATION_H