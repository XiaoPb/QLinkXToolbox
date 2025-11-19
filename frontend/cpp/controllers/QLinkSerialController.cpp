#include "QLinkSerialController.h"
#include <QDebug>
#include <QDateTime>
#include <QFile>
#include <QTextStream>
#include <QRegularExpression>
#include <QStandardPaths>
#include <QDir>
#include <random>

QLinkSerialController::QLinkSerialController(QObject* parent)
    : QObject(parent)
{
    qDebug() << "QLinkSerialController created";
    
    // 初始化定时器
    m_connectionTimer = new QTimer(this);
    m_statisticsTimer = new QTimer(this);
    
    // 连接定时器信号
    connect(m_statisticsTimer, &QTimer::timeout, this, &QLinkSerialController::onStatisticsTimer);
    
    // 启动统计定时器（每秒更新一次）
    m_statisticsTimer->start(1000);
    
    // 初始化可用串口列表（模拟数据）
    m_availablePorts = {"COM1", "COM2", "COM3", "COM4", "COM5"};
    
    qDebug() << "QLinkSerialController initialized with" << m_availablePorts.size() << "available ports";
}

QLinkSerialController::~QLinkSerialController()
{
    if (m_isConnected) {
        disconnectSerial();
    }
    
    if (m_connectionTimer) {
        m_connectionTimer->stop();
        delete m_connectionTimer;
    }
    
    if (m_statisticsTimer) {
        m_statisticsTimer->stop();
        delete m_statisticsTimer;
    }
    
    qDebug() << "QLinkSerialController destroyed";
}

// 属性读取器实现
bool QLinkSerialController::isConnected() const { return m_isConnected; }
QStringList QLinkSerialController::availablePorts() const { return m_availablePorts; }
int QLinkSerialController::portIndex() const { return m_portIndex; }
int QLinkSerialController::baudRate() const { return m_baudRate; }
int QLinkSerialController::dataBits() const { return m_dataBits; }
double QLinkSerialController::stopBits() const { return m_stopBits; }
int QLinkSerialController::parity() const { return m_parity; }
int QLinkSerialController::flowControl() const { return m_flowControl; }
QString QLinkSerialController::receivedData() const { return m_receivedData; }
int QLinkSerialController::sentBytes() const { return m_sentBytes; }
int QLinkSerialController::receivedBytes() const { return m_receivedBytes; }
int QLinkSerialController::sendRate() const { return m_sendRate; }
int QLinkSerialController::receiveRate() const { return m_receiveRate; }
QString QLinkSerialController::connectionTime() const 
{ 
    if (!m_isConnected) return "00:00:00";
    
    qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - m_connectionStartTime;
    int hours = elapsed / 3600000;
    int minutes = (elapsed % 3600000) / 60000;
    int seconds = (elapsed % 60000) / 1000;
    
    return QString("%1:%2:%3")
        .arg(hours, 2, 10, QChar('0'))
        .arg(minutes, 2, 10, QChar('0'))
        .arg(seconds, 2, 10, QChar('0'));
}
int QLinkSerialController::errorCount() const { return m_errorCount; }

// 属性设置器实现
void QLinkSerialController::setPortIndex(int index)
{
    if (m_portIndex != index && index >= 0 && index < m_availablePorts.size()) {
        m_portIndex = index;
        emit portIndexChanged(m_portIndex);
        qDebug() << "Port index changed to:" << m_portIndex;
    }
}

void QLinkSerialController::setBaudRate(int rate)
{
    if (m_baudRate != rate) {
        m_baudRate = rate;
        emit baudRateChanged(m_baudRate);
        qDebug() << "Baud rate changed to:" << m_baudRate;
    }
}

void QLinkSerialController::setDataBits(int bits)
{
    if (m_dataBits != bits) {
        m_dataBits = bits;
        emit dataBitsChanged(m_dataBits);
        qDebug() << "Data bits changed to:" << m_dataBits;
    }
}

void QLinkSerialController::setStopBits(double bits)
{
    if (m_stopBits != bits) {
        m_stopBits = bits;
        emit stopBitsChanged(m_stopBits);
        qDebug() << "Stop bits changed to:" << m_stopBits;
    }
}

void QLinkSerialController::setParity(int parity)
{
    if (m_parity != parity) {
        m_parity = parity;
        emit parityChanged(m_parity);
        qDebug() << "Parity changed to:" << m_parity;
    }
}

void QLinkSerialController::setFlowControl(int control)
{
    if (m_flowControl != control) {
        m_flowControl = control;
        emit flowControlChanged(m_flowControl);
        qDebug() << "Flow control changed to:" << m_flowControl;
    }
}

// 公共槽函数实现
void QLinkSerialController::connectSerial()
{
    if (m_isConnected) {
        emit errorOccurred("串口已经连接");
        return;
    }
    
    if (m_portIndex < 0 || m_portIndex >= m_availablePorts.size()) {
        emit errorOccurred("请选择有效的串口");
        return;
    }
    
    // 模拟串口连接过程
    qDebug() << "Connecting to port:" << m_availablePorts[m_portIndex];
    
    // 模拟连接延迟
    QTimer::singleShot(1000, this, [this]() {
        m_isConnected = true;
        m_connectionStartTime = QDateTime::currentMSecsSinceEpoch();
        
        emit isConnectedChanged(m_isConnected);
        emit connectionStatusChanged("连接成功");
        
        qDebug() << "Serial port connected successfully";
        
        // 开始模拟数据接收
        simulateDataReceiving();
    });
    
    emit connectionStatusChanged("正在连接...");
}

void QLinkSerialController::disconnectSerial()
{
    if (!m_isConnected) {
        emit errorOccurred("串口未连接");
        return;
    }
    
    // 模拟断开连接
    m_isConnected = false;
    emit isConnectedChanged(m_isConnected);
    emit connectionStatusChanged("已断开连接");
    
    qDebug() << "Serial port disconnected";
}

void QLinkSerialController::refreshPorts()
{
    // 模拟刷新串口列表
    QStringList newPorts = {"COM1", "COM2", "COM3", "COM4", "COM5"};
    
    // 随机添加或移除一个端口来模拟变化
    static bool addPort = true;
    if (addPort) {
        newPorts << "COM6";
    } else {
        if (newPorts.size() > 1) {
            newPorts.removeLast();
        }
    }
    addPort = !addPort;
    
    m_availablePorts = newPorts;
    emit availablePortsChanged(m_availablePorts);
    
    qDebug() << "Ports refreshed. Available ports:" << m_availablePorts;
}

void QLinkSerialController::sendData(const QString& data)
{
    if (!m_isConnected) {
        emit errorOccurred("请先连接串口");
        return;
    }
    
    if (data.isEmpty()) {
        emit errorOccurred("发送数据不能为空");
        return;
    }
    
    // 模拟数据发送
    int bytes = data.toUtf8().size();
    m_sentBytes += bytes;
    m_tempSentBytes += bytes;
    
    emit sentBytesChanged(m_sentBytes);
    emit dataSent(data);
    
    qDebug() << "Data sent:" << data << "(" << bytes << "bytes)";
    
    // 模拟数据回显（用于演示）
    QTimer::singleShot(100, this, [this, data]() {
        QString echoData = "[Echo] " + data;
        m_receivedData += echoData + "\n";
        m_receivedBytes += echoData.toUtf8().size();
        m_tempReceivedBytes += echoData.toUtf8().size();
        
        emit receivedDataChanged(m_receivedData);
        emit receivedBytesChanged(m_receivedBytes);
        emit dataReceived(echoData);
    });
}

void QLinkSerialController::sendHexData(const QString& hexData)
{
    if (!m_isConnected) {
        emit errorOccurred("请先连接串口");
        return;
    }
    
    QString cleanHex = hexData;
    cleanHex.remove(QRegularExpression("[^0-9A-Fa-f]"));
    
    if (cleanHex.isEmpty()) {
        emit errorOccurred("无效的十六进制数据");
        return;
    }
    
    if (cleanHex.length() % 2 != 0) {
        emit errorOccurred("十六进制数据长度必须为偶数");
        return;
    }
    
    // 模拟十六进制数据发送
    int bytes = cleanHex.length() / 2;
    m_sentBytes += bytes;
    m_tempSentBytes += bytes;
    
    emit sentBytesChanged(m_sentBytes);
    emit dataSent("[HEX] " + cleanHex);
    
    qDebug() << "Hex data sent:" << cleanHex << "(" << bytes << "bytes)";
}

void QLinkSerialController::clearReceivedData()
{
    m_receivedData.clear();
    emit receivedDataChanged(m_receivedData);
    qDebug() << "Received data cleared";
}

void QLinkSerialController::saveReceivedData()
{
    if (m_receivedData.isEmpty()) {
        emit errorOccurred("没有数据可保存");
        return;
    }
    
    // 获取文档目录路径
    QString documentsPath = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    QString saveDir = documentsPath + "/GLinkXToolbox";
    
    // 创建目录（如果不存在）
    QDir dir;
    if (!dir.exists(saveDir)) {
        dir.mkpath(saveDir);
    }
    
    // 生成文件名
    QString fileName = saveDir + "/" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") + "_serial_data.txt";
    
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        stream << m_receivedData;
        file.close();
        
        emit connectionStatusChanged("数据已保存到: " + fileName);
        qDebug() << "Data saved to:" << fileName;
    } else {
        emit errorOccurred("无法保存文件: " + fileName);
    }
}

// 私有方法实现
void QLinkSerialController::updateStatistics()
{
    // 更新发送和接收速率
    m_sendRate = m_tempSentBytes;
    m_receiveRate = m_tempReceivedBytes;
    
    // 重置临时计数器
    m_tempSentBytes = 0;
    m_tempReceivedBytes = 0;
    
    emit sendRateChanged(m_sendRate);
    emit receiveRateChanged(m_receiveRate);
    emit connectionTimeChanged(connectionTime());
}

void QLinkSerialController::handleSerialError(const QString& error)
{
    m_errorCount++;
    emit errorCountChanged(m_errorCount);
    emit errorOccurred(error);
    qDebug() << "Serial error:" << error;
}

void QLinkSerialController::simulateDataReceiving()
{
    if (!m_isConnected) return;
    
    // 模拟随机数据接收
    static int counter = 0;
    QTimer::singleShot(2000, this, [this]() {
        if (m_isConnected) {
            // 使用C++标准库的随机数生成器
            static std::random_device rd;
            static std::mt19937 gen(rd());
            std::uniform_int_distribution<> tempDist(20, 29);  // 温度范围20-29°C
            std::uniform_int_distribution<> humidityDist(40, 59);  // 湿度范围40-59%
            
            QString randomData = QString("[Data %1] Temperature: %2°C, Humidity: %3%")
                .arg(++counter)
                .arg(tempDist(gen))
                .arg(humidityDist(gen));
            
            m_receivedData += randomData + "\n";
            int bytes = randomData.toUtf8().size();
            m_receivedBytes += bytes;
            m_tempReceivedBytes += bytes;
            
            emit receivedDataChanged(m_receivedData);
            emit receivedBytesChanged(m_receivedBytes);
            emit dataReceived(randomData);
            
            // 继续模拟接收
            simulateDataReceiving();
        }
    });
}

// 私有槽函数实现
void QLinkSerialController::onStatisticsTimer()
{
    updateStatistics();
}