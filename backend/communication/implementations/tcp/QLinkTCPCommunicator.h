#pragma once

#ifndef QLINKTCPCOMMUNICATOR_H
#define QLINKTCPCOMMUNICATOR_H

#include <QObject>
#include <QTcpSocket>
#include <QTcpServer>
#include <QTimer>
#include <QHostAddress>
#include "QLinkCommunicationInterface.h"

class QLinkTCPCommunicator : public QLinkCommunicationInterface
{
    Q_OBJECT

public:
    explicit QLinkTCPCommunicator(QObject* parent = nullptr);
    virtual ~QLinkTCPCommunicator();

    // 重写基类抽象方法
    bool doConnect(const QLinkSharedTypes::CommunicationConfig& config) override;
    bool doDisconnect() override;
    bool doSendData(const QByteArray& data) override;
    QByteArray doReceiveData() override;
    QList<QLinkSharedTypes::DeviceInfo> doDiscoverDevices() override;
    bool doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) override;

    // TCP特有方法
    bool startServer(int port);
    bool stopServer();
    bool isServerRunning() const;
    QList<QTcpSocket*> getConnectedClients() const;
    void disconnectClient(QTcpSocket* client);

protected:
    // 重写保护方法
    void onHeartbeatTimeout() override;
    void onDataAvailable() override;

private slots:
    void onNewConnection();
    void onClientDisconnected();
    void onClientDataReady();
    void onSocketError(QAbstractSocket::SocketError error);
    void onServerError(QAbstractSocket::SocketError error);

private:
    void initializeSocket();
    void cleanupSocket();
    void initializeServer();
    void cleanupServer();
    bool configureSocket(const QLinkSharedTypes::CommunicationConfig& config);
    
    // 连接管理
    void addClient(QTcpSocket* client);
    void removeClient(QTcpSocket* client);

private:
    QTcpSocket* m_tcpSocket;           // 客户端模式使用的socket
    QTcpServer* m_tcpServer;           // 服务器模式使用的server
    QTimer* m_heartbeatTimer;          // 心跳定时器
    QTimer* m_reconnectTimer;          // 重连定时器
    
    QList<QTcpSocket*> m_connectedClients; // 服务器模式下的客户端列表
    QByteArray m_receiveBuffer;         // 接收缓冲区
    
    bool m_isServerMode;               // 是否为服务器模式
    QString m_currentHost;              // 当前连接的主机
    int m_currentPort;                 // 当前连接的端口
    int m_reconnectAttempts;           // 重连尝试次数
    int m_maxReconnectAttempts;        // 最大重连尝试次数
};

#endif // QLINKTCPCOMMUNICATOR_H