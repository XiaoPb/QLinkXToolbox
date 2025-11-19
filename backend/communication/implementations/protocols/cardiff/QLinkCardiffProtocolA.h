#pragma once

#ifndef QLINKCARDIFFPROTOCOLA_H
#define QLINKCARDIFFPROTOCOLA_H

#include <QObject>
#include <QByteArray>
#include <QVariantMap>
#include <QTimer>
#include <QCryptographicHash>
#include "QLinkProtocolsInterface.h"

class QLinkCardiffProtocolA : public QLinkProtocolsInterface
{
    Q_OBJECT

public:
    explicit QLinkCardiffProtocolA(QObject* parent = nullptr);
    virtual ~QLinkCardiffProtocolA();

    // 协议基础方法
    bool initialize(const QLinkSharedTypes::ProtocolConfig& config) override;
    bool isInitialized() const override;
    QString getProtocolName() const override;
    QString getProtocolVersion() const override;

    // 数据包处理
    QByteArray encodePacket(const QVariantMap& data) override;
    QVariantMap decodePacket(const QByteArray& packet) override;
    bool validatePacket(const QByteArray& packet) override;
    
    // 错误处理
    QString getLastError() const override;
    void clearError() override;

    // 协议特定功能
    QByteArray generateHandshake() override;
    bool validateHandshake(const QByteArray& response) override;
    QByteArray generateHeartbeat() override;
    bool validateHeartbeat(const QByteArray& response) override;

public slots:
    void onDataReceived(const QByteArray& data) override;

private slots:
    void onHeartbeatTimeout();
    void processReceivedData();

private:
    // 协议配置
    QString m_deviceId;
    QString m_sessionKey;
    quint16 m_sequenceNumber;
    quint8 m_packetType;
    
    // 协议状态
    bool m_isInitialized;
    bool m_handshakeCompleted;
    bool m_heartbeatEnabled;
    
    // 数据缓冲区
    QByteArray m_receiveBuffer;
    QByteArray m_packetBuffer;
    
    // 定时器
    QTimer* m_heartbeatTimer;
    
    // 错误信息
    QString m_lastError;
    
    // 私有方法
    void initializeProtocolDefaults();
    QByteArray calculateChecksum(const QByteArray& data) const;
    QByteArray encryptData(const QByteArray& data) const;
    QByteArray decryptData(const QByteArray& data) const;
    QByteArray buildPacketHeader(quint8 type, quint16 length) const;
    bool parsePacketHeader(const QByteArray& header, quint8& type, quint16& length) const;
    QByteArray serializeData(const QVariantMap& data) const;
    QVariantMap deserializeData(const QByteArray& data) const;
    void startHeartbeat();
    void stopHeartbeat();
};

#endif // QLINKCARDIFFPROTOCOLA_H