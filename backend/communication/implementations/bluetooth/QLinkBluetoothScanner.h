#pragma once

#ifndef QLINKBLUETOOTHSCANNER_H
#define QLINKBLUETOOTHSCANNER_H

#include <QObject>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothLocalDevice>
#include <QBluetoothServiceDiscoveryAgent>
#include <QTimer>
#include <QList>
#include "QLinkSharedTypes.h"

class QLinkBluetoothScanner : public QObject
{
    Q_OBJECT

public:
    explicit QLinkBluetoothScanner(QObject* parent = nullptr);
    virtual ~QLinkBluetoothScanner();

    // 扫描控制
    bool startScan(int timeoutMs = 10000);
    void stopScan();
    bool isScanning() const;
    
    // 设备管理
    QList<QLinkSharedTypes::DeviceInfo> getDiscoveredDevices() const;
    QList<QLinkSharedTypes::DeviceInfo> getPairedDevices() const;
    bool pairDevice(const QString& deviceAddress);
    bool unpairDevice(const QString& deviceAddress);
    
    // 设备信息
    QString getLocalDeviceName() const;
    bool isBluetoothAvailable() const;
    
    // 服务发现
    void discoverServices(const QString& deviceAddress);
    QList<QBluetoothServiceInfo> getDiscoveredServices() const;

public slots:
    void onScanTimeout();

signals:
    void deviceDiscovered(const QLinkSharedTypes::DeviceInfo& device);
    void deviceLost(const QLinkSharedTypes::DeviceInfo& device);
    void scanStarted();
    void scanFinished(const QList<QLinkSharedTypes::DeviceInfo>& devices);
    void scanError(const QString& error);
    void serviceDiscovered(const QBluetoothServiceInfo& service);
    void bluetoothStatusChanged(bool available);

private slots:
    void onDeviceDiscovered(const QBluetoothDeviceInfo& device);
    void onDiscoveryFinished();
    void onDiscoveryError(QBluetoothDeviceDiscoveryAgent::Error error);
    void onServiceDiscovered(const QBluetoothServiceInfo& service);
    void onServiceDiscoveryFinished();
    void onHostModeChanged(QBluetoothLocalDevice::HostMode mode);

private:
    QBluetoothDeviceDiscoveryAgent* m_discoveryAgent;
    QBluetoothLocalDevice* m_localDevice;
    QBluetoothServiceDiscoveryAgent* m_serviceAgent;
    QTimer* m_scanTimer;
    
    QList<QLinkSharedTypes::DeviceInfo> m_discoveredDevices;
    QList<QBluetoothServiceInfo> m_discoveredServices;
    
    bool m_isScanning;
    
    void initializeScanner();
    void cleanupScanner();
    QLinkSharedTypes::DeviceInfo bluetoothDeviceToDeviceInfo(const QBluetoothDeviceInfo& device) const;
    void updateBluetoothStatus();
};

#endif // QLINKBLUETOOTHSCANNER_H