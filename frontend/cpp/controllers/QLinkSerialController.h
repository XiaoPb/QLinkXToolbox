#pragma once

#ifndef QLINKSERIALCONTROLLER_H
#define QLINKSERIALCONTROLLER_H

#include <QObject>
#include <QStringList>
#include <QTimer>

class QLinkSerialController : public QObject{
    Q_OBJECT

    // 串口连接状态
    Q_PROPERTY(bool isConnected READ isConnected NOTIFY isConnectedChanged)
    
    // 可用串口列表
    Q_PROPERTY(QStringList availablePorts READ availablePorts NOTIFY availablePortsChanged)
    
    // 当前选择的串口索引
    Q_PROPERTY(int portIndex READ portIndex WRITE setPortIndex NOTIFY portIndexChanged)
    
    // 波特率
    Q_PROPERTY(int baudRate READ baudRate WRITE setBaudRate NOTIFY baudRateChanged)
    
    // 数据位
    Q_PROPERTY(int dataBits READ dataBits WRITE setDataBits NOTIFY dataBitsChanged)
    
    // 停止位
    Q_PROPERTY(double stopBits READ stopBits WRITE setStopBits NOTIFY stopBitsChanged)
    
    // 校验位
    Q_PROPERTY(int parity READ parity WRITE setParity NOTIFY parityChanged)
    
    // 流控制
    Q_PROPERTY(int flowControl READ flowControl WRITE setFlowControl NOTIFY flowControlChanged)
    
    // 接收到的数据
    Q_PROPERTY(QString receivedData READ receivedData NOTIFY receivedDataChanged)
    
    // 统计信息
    Q_PROPERTY(int sentBytes READ sentBytes NOTIFY sentBytesChanged)
    Q_PROPERTY(int receivedBytes READ receivedBytes NOTIFY receivedBytesChanged)
    Q_PROPERTY(int sendRate READ sendRate NOTIFY sendRateChanged)
    Q_PROPERTY(int receiveRate READ receiveRate NOTIFY receiveRateChanged)
    Q_PROPERTY(QString connectionTime READ connectionTime NOTIFY connectionTimeChanged)
    Q_PROPERTY(int errorCount READ errorCount NOTIFY errorCountChanged)

public:
    explicit QLinkSerialController(QObject* parent = nullptr);
    virtual ~QLinkSerialController();

    // 属性读取器
    bool isConnected() const;
    QStringList availablePorts() const;
    int portIndex() const;
    int baudRate() const;
    int dataBits() const;
    double stopBits() const;
    int parity() const;
    int flowControl() const;
    QString receivedData() const;
    int sentBytes() const;
    int receivedBytes() const;
    int sendRate() const;
    int receiveRate() const;
    QString connectionTime() const;
    int errorCount() const;

public slots:
    // 串口操作
    void connectSerial();
    void disconnectSerial();
    void refreshPorts();
    
    // 数据发送
    void sendData(const QString& data);
    void sendHexData(const QString& hexData);
    
    // 数据管理
    void clearReceivedData();
    void saveReceivedData();

signals:
    // 属性变化信号
    void isConnectedChanged(bool connected);
    void availablePortsChanged(const QStringList& ports);
    void portIndexChanged(int index);
    void baudRateChanged(int rate);
    void dataBitsChanged(int bits);
    void stopBitsChanged(double bits);
    void parityChanged(int parity);
    void flowControlChanged(int control);
    void receivedDataChanged(const QString& data);
    void sentBytesChanged(int bytes);
    void receivedBytesChanged(int bytes);
    void sendRateChanged(int rate);
    void receiveRateChanged(int rate);
    void connectionTimeChanged(const QString& time);
    void errorCountChanged(int count);
    
    // 操作结果信号
    void connectionStatusChanged(const QString& status);
    void dataSent(const QString& data);
    void dataReceived(const QString& data);
    void errorOccurred(const QString& error);

private:
    // 属性设置器
    void setPortIndex(int index);
    void setBaudRate(int rate);
    void setDataBits(int bits);
    void setStopBits(double bits);
    void setParity(int parity);
    void setFlowControl(int control);
    
    // 私有方法
    void updateStatistics();
    void handleSerialError(const QString& error);
    void simulateDataReceiving(); // 用于演示的模拟数据接收

private slots:
    void onStatisticsTimer();

private:
    // 串口状态
    bool m_isConnected = false;
    QStringList m_availablePorts;
    int m_portIndex = 0;
    int m_baudRate = 115200;
    int m_dataBits = 8;
    double m_stopBits = 1.0;
    int m_parity = 0;
    int m_flowControl = 0;
    
    // 数据管理
    QString m_receivedData;
    int m_sentBytes = 0;
    int m_receivedBytes = 0;
    int m_sendRate = 0;
    int m_receiveRate = 0;
    int m_errorCount = 0;
    
    // 连接时间管理
    QTimer* m_connectionTimer = nullptr;
    QTimer* m_statisticsTimer = nullptr;
    qint64 m_connectionStartTime = 0;
    
    // 统计临时变量
    int m_tempSentBytes = 0;
    int m_tempReceivedBytes = 0;
};

#endif // QLINKSERIALCONTROLLER_H