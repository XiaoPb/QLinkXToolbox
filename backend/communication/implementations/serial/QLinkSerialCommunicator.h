#pragma once

#ifndef QLINKSERIALCOMMUNICATOR_H
#define QLINKSERIALCOMMUNICATOR_H

#include <QObject>
#include <QSerialPort>
#include <QSerialPortInfo>
#include <QTimer>
#include "QLinkCommunicationInterface.h"

class QLinkSerialCommunicator : public QLinkCommunicationInterface
{
    Q_OBJECT

public:
    explicit QLinkSerialCommunicator(QObject* parent = nullptr);
    virtual ~QLinkSerialCommunicator();

    // 重写基类抽象方法
    bool doConnect(const QLinkSharedTypes::CommunicationConfig& config) override;
    bool doDisconnect() override;
    bool doSendData(const QByteArray& data) override;
    QByteArray doReceiveData() override;
    QList<QLinkSharedTypes::DeviceInfo> doDiscoverDevices() override;
    bool doSetCurrentDevice(const QLinkSharedTypes::DeviceInfo& device) override;

    // 串口特有方法
    QList<QSerialPortInfo> getAvailablePorts() const;
    bool setPort(const QString& portName);
    bool setBaudRate(int baudRate);
    bool setDataBits(QSerialPort::DataBits dataBits);
    bool setParity(QSerialPort::Parity parity);
    bool setStopBits(QSerialPort::StopBits stopBits);
    bool setFlowControl(QSerialPort::FlowControl flowControl);

protected:
    // 重写保护方法
    void onHeartbeatTimeout() override;
    void onDataAvailable() override;

private slots:
    void onSerialDataReady();
    void onSerialError(QSerialPort::SerialPortError error);

private:
    QSerialPort* m_serialPort;
    QByteArray m_receiveBuffer;
    QTimer* m_readTimer;
    
    void initializeSerialPort();
    void cleanupSerialPort();
    bool configureSerialPort(const QLinkSharedTypes::CommunicationConfig& config);
    QSerialPort::DataBits intToDataBits(int dataBits);
    QSerialPort::Parity intToParity(int parity);
    QSerialPort::StopBits intToStopBits(int stopBits);
    QSerialPort::FlowControl intToFlowControl(int flowControl);
};

#endif // QLINKSERIALCOMMUNICATOR_H