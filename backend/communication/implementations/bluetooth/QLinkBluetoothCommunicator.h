#pragma once

#ifndef QLINKBLUETOOTHCOMMUNICATOR_H
#define QLINKBLUETOOTHCOMMUNICATOR_H

#include <QObject>
#include <QBluetoothSocket>
#include <QTimer>
#include "QLinkCommunicationInterface.h"
#include "QLinkBluetoothScanner.h"

class QLinkBluetoothCommunicator : public QLinkCommunicationInterface
{
    Q_OBJECT

public:
    explicit QLinkBluetoothCommunicator(QObject* parent = nullptr);
    virtual ~QLinkBluetoothCommunicator();

    // 重写基类抽象方法
    bool doConnect(const QLinkSharedTypes::CommunicationConfig& config) override;
    bool doDisconnect() override;
    bool doSendData(const QByteArray& data) override;
    QByteArray doReceiveData() override;
    QList<QLinkSharedTypes::DeviceInfo> doDiscoverDevices() override;
    bool doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) override;

    // 蓝牙特有方法 - 通过QLinkBluetoothScanner提供
    QList<QLinkSharedTypes::DeviceInfo> getPairedDevices() const;
    bool pairDevice(const QString& deviceAddress);
    bool unpairDevice(const QString& deviceAddress);
    QString getLocalDeviceName() const;
    bool isBluetoothAvailable() const;
    
    // 扫描控制方法
    bool startDeviceScan(int timeoutMs = 10000);
    void stopDeviceScan();
    bool isScanning() const;
    void discoverServices(const QString& deviceAddress);
    QList<QBluetoothServiceInfo> getDiscoveredServices() const;

signals:
    // 扫描相关信号
    void deviceDiscovered(const QLinkSharedTypes::DeviceInfo& device);
    void deviceLost(const QLinkSharedTypes::DeviceInfo& device);
    void scanStarted();
    void scanFinished(const QList<QLinkSharedTypes::DeviceInfo>& devices);
    void scanError(const QString& error);
    void serviceDiscovered(const QBluetoothServiceInfo& service);
    void bluetoothStatusChanged(bool available);

protected:
    // 重写保护方法
    void onHeartbeatTimeout() override;
    void onDataAvailable() override;

private slots:
    // 蓝牙socket相关槽函数
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketError(QBluetoothSocket::SocketError error);
    void onSocketReadyRead();
    
    // 扫描器相关槽函数
    void onScannerDeviceDiscovered(const QLinkSharedTypes::DeviceInfo& device);
    void onScannerDeviceLost(const QLinkSharedTypes::DeviceInfo& device);
    void onScannerScanStarted();
    void onScannerScanFinished(const QList<QLinkSharedTypes::DeviceInfo>& devices);
    void onScannerScanError(const QString& error);
    void onScannerServiceDiscovered(const QBluetoothServiceInfo& service);
    void onScannerBluetoothStatusChanged(bool available);

private:
    QLinkBluetoothScanner* m_scanner;
    QBluetoothSocket* m_bluetoothSocket;
    QTimer* m_heartbeatTimer;
    QByteArray m_receiveBuffer;
    
    QString m_currentDeviceAddress;
    QString m_currentServiceUuid;
    
    void initializeBluetooth();
    void cleanupBluetooth();
    bool configureBluetooth(const QLinkSharedTypes::CommunicationConfig& config);
    QBluetoothUuid stringToUuid(const QString& uuidString) const;
    void connectScannerSignals();
    void disconnectScannerSignals();
};

#endif // QLINKBLUETOOTHCOMMUNICATOR_H