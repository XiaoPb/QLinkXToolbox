#pragma once

#ifndef QLINKPROTOCOLSINTERFACE_H
#define QLINKPROTOCOLSINTERFACE_H

#include <QObject>
#include <QByteArray>
#include <QVariantMap>
#include "QLinkSharedTypes.h"

class QLinkProtocolsInterface : public QObject
{
    Q_OBJECT

public:
    explicit QLinkProtocolsInterface(QObject* parent = nullptr);
    virtual ~QLinkProtocolsInterface();

    // 协议基础方法
    virtual bool initialize(const QLinkSharedTypes::ProtocolConfig& config) = 0;
    virtual bool isInitialized() const = 0;
    virtual QString getProtocolName() const = 0;
    virtual QString getProtocolVersion() const = 0;

    // 数据包处理
    virtual QByteArray encodePacket(const QVariantMap& data) = 0;
    virtual QVariantMap decodePacket(const QByteArray& packet) = 0;
    virtual bool validatePacket(const QByteArray& packet) = 0;
    
    // 错误处理
    virtual QString getLastError() const = 0;
    virtual void clearError() = 0;

    // 协议特定功能
    virtual QByteArray generateHandshake() = 0;
    virtual bool validateHandshake(const QByteArray& response) = 0;
    virtual QByteArray generateHeartbeat() = 0;
    virtual bool validateHeartbeat(const QByteArray& response) = 0;

public slots:
    virtual void onDataReceived(const QByteArray& data) = 0;

signals:
    void packetReady(const QVariantMap& packet);
    void errorOccurred(const QString& error);
    void handshakeCompleted();
    void heartbeatReceived();
    void protocolInitialized();
};

#endif // QLINKPROTOCOLSINTERFACE_H