#include "QLinkCardiffProtocolA.h"
#include <QDebug>
#include <QDataStream>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QLinkSharedTypes.h>

QLinkCardiffProtocolA::QLinkCardiffProtocolA(QObject* parent)
    : QLinkProtocolsInterface(parent)
    , m_sequenceNumber(0)
    , m_packetType(0)
    , m_isInitialized(false)
    , m_handshakeCompleted(false)
    , m_heartbeatEnabled(false)
    , m_heartbeatTimer(nullptr)
{
    qDebug() << "QLinkCardiffProtocolA created";
    initializeProtocolDefaults();
}

QLinkCardiffProtocolA::~QLinkCardiffProtocolA()
{
    qDebug() << "QLinkCardiffProtocolA destroyed";
    stopHeartbeat();
}

void QLinkCardiffProtocolA::initializeProtocolDefaults()
{
    m_deviceId = QString("GLinkX_%1").arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));
    m_sessionKey = QString("CardiffA_%1").arg(QDateTime::currentMSecsSinceEpoch());
    
    m_heartbeatTimer = new QTimer(this);
    connect(m_heartbeatTimer, &QTimer::timeout, this, &QLinkCardiffProtocolA::onHeartbeatTimeout);
}

bool QLinkCardiffProtocolA::initialize(const QLinkSharedTypes::ProtocolConfig& config)
{
    if (m_isInitialized) {
        m_lastError = "Protocol already initialized";
        return false;
    }
    
    // 从配置中提取参数
    if (config.contains("deviceId")) {
        m_deviceId = config.value("deviceId").toString();
    }
    
    if (config.contains("sessionKey")) {
        m_sessionKey = config.value("sessionKey").toString();
    }
    
    if (config.contains("heartbeatEnabled")) {
        m_heartbeatEnabled = config.value("heartbeatEnabled").toBool();
    }
    
    if (config.contains("heartbeatInterval")) {
        int interval = config.value("heartbeatInterval").toInt();
        if (interval > 0) {
            m_heartbeatTimer->setInterval(interval);
        }
    }
    
    m_isInitialized = true;
    qDebug() << "Cardiff Protocol A initialized with deviceId:" << m_deviceId;
    emit protocolInitialized();
    
    return true;
}

bool QLinkCardiffProtocolA::isInitialized() const
{
    return m_isInitialized;
}

QString QLinkCardiffProtocolA::getProtocolName() const
{
    return QString("Cardiff Protocol A");
}

QString QLinkCardiffProtocolA::getProtocolVersion() const
{
    return QString("1.0.0");
}

QByteArray QLinkCardiffProtocolA::encodePacket(const QVariantMap& data)
{
    if (!m_isInitialized) {
        m_lastError = "Protocol not initialized";
        return QByteArray();
    }
    
    try {
        // 序列化数据
        QByteArray payload = serializeData(data);
        
        // 构建数据包
        quint8 packetType = 0x01; // 数据包类型
        quint16 payloadLength = static_cast<quint16>(payload.size());
        
        QByteArray header = buildPacketHeader(packetType, payloadLength);
        QByteArray encryptedPayload = encryptData(payload);
        QByteArray checksum = calculateChecksum(encryptedPayload);
        
        // 组装完整数据包
        QByteArray packet;
        packet.append(header);
        packet.append(encryptedPayload);
        packet.append(checksum);
        
        m_sequenceNumber++;
        
        qDebug() << "Packet encoded:" << packet.size() << "bytes";
        return packet;
        
    } catch (const std::exception& e) {
        m_lastError = QString("Packet encoding error: %1").arg(e.what());
        return QByteArray();
    }
}

QVariantMap QLinkCardiffProtocolA::decodePacket(const QByteArray& packet)
{
    if (!m_isInitialized) {
        m_lastError = "Protocol not initialized";
        return QVariantMap();
    }
    
    if (!validatePacket(packet)) {
        m_lastError = "Invalid packet format";
        return QVariantMap();
    }
    
    try {
        // 解析包头
        quint8 packetType;
        quint16 payloadLength;
        QByteArray header = packet.left(8);
        if (!parsePacketHeader(header, packetType, payloadLength)) {
            m_lastError = "Failed to parse packet header";
            return QVariantMap();
        }
        
        // 提取有效载荷
        QByteArray encryptedPayload = packet.mid(8, payloadLength);
        QByteArray payload = decryptData(encryptedPayload);
        
        // 反序列化数据
        QVariantMap data = deserializeData(payload);
        
        qDebug() << "Packet decoded:" << data.size() << "fields";
        return data;
        
    } catch (const std::exception& e) {
        m_lastError = QString("Packet decoding error: %1").arg(e.what());
        return QVariantMap();
    }
}

bool QLinkCardiffProtocolA::validatePacket(const QByteArray& packet)
{
    if (packet.size() < 12) { // 最小包长度：包头8字节 + 校验和4字节
        return false;
    }
    
    // 检查包头标识
    if (packet[0] != 0xAA || packet[1] != 0x55) {
        return false;
    }
    
    // 提取校验和
    QByteArray receivedChecksum = packet.right(4);
    QByteArray dataWithoutChecksum = packet.left(packet.size() - 4);
    QByteArray calculatedChecksum = calculateChecksum(dataWithoutChecksum.mid(8));
    
    return receivedChecksum == calculatedChecksum;
}

QString QLinkCardiffProtocolA::getLastError() const
{
    return m_lastError;
}

void QLinkCardiffProtocolA::clearError()
{
    m_lastError.clear();
}

QByteArray QLinkCardiffProtocolA::generateHandshake()
{
    QVariantMap handshakeData;
    handshakeData["protocol"] = getProtocolName();
    handshakeData["version"] = getProtocolVersion();
    handshakeData["deviceId"] = m_deviceId;
    handshakeData["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    
    return encodePacket(handshakeData);
}

bool QLinkCardiffProtocolA::validateHandshake(const QByteArray& response)
{
    if (!validatePacket(response)) {
        return false;
    }
    
    QVariantMap responseData = decodePacket(response);
    if (responseData.isEmpty()) {
        return false;
    }
    
    // 检查握手响应是否有效
    if (responseData.contains("status") && responseData["status"].toString() == "OK") {
        m_handshakeCompleted = true;
        emit handshakeCompleted();
        return true;
    }
    
    return false;
}

QByteArray QLinkCardiffProtocolA::generateHeartbeat()
{
    QVariantMap heartbeatData;
    heartbeatData["type"] = "heartbeat";
    heartbeatData["timestamp"] = QDateTime::currentMSecsSinceEpoch();
    heartbeatData["sequence"] = m_sequenceNumber;
    
    return encodePacket(heartbeatData);
}

bool QLinkCardiffProtocolA::validateHeartbeat(const QByteArray& response)
{
    if (!validatePacket(response)) {
        return false;
    }
    
    QVariantMap responseData = decodePacket(response);
    if (responseData.isEmpty()) {
        return false;
    }
    
    if (responseData.contains("type") && responseData["type"].toString() == "heartbeat_ack") {
        emit heartbeatReceived();
        return true;
    }
    
    return false;
}

void QLinkCardiffProtocolA::onDataReceived(const QByteArray& data)
{
    m_receiveBuffer.append(data);
    processReceivedData();
}

void QLinkCardiffProtocolA::onHeartbeatTimeout()
{
    if (m_heartbeatEnabled && m_isInitialized) {
        QByteArray heartbeat = generateHeartbeat();
        emit packetReady({{ "type", "heartbeat" }, { "data", heartbeat }});
    }
}

void QLinkCardiffProtocolA::processReceivedData()
{
    while (m_receiveBuffer.size() >= 12) { // 最小包长度
        // 查找包头
        int headerPos = m_receiveBuffer.indexOf(QByteArray("\xAA\x55", 2));
        if (headerPos == -1) {
            // 没有找到包头，清空缓冲区
            m_receiveBuffer.clear();
            return;
        }
        
        if (headerPos > 0) {
            // 移除包头前的无效数据
            m_receiveBuffer.remove(0, headerPos);
        }
        
        if (m_receiveBuffer.size() < 12) {
            return; // 数据不足
        }
        
        // 解析包头获取包长度
        quint8 packetType;
        quint16 payloadLength;
        if (!parsePacketHeader(m_receiveBuffer.left(8), packetType, payloadLength)) {
            // 包头无效，移除第一个字节继续查找
            m_receiveBuffer.remove(0, 1);
            continue;
        }
        
        int totalPacketLength = 8 + payloadLength + 4; // 包头 + 有效载荷 + 校验和
        if (m_receiveBuffer.size() < totalPacketLength) {
            return; // 数据不足
        }
        
        // 提取完整数据包
        QByteArray packet = m_receiveBuffer.left(totalPacketLength);
        m_receiveBuffer.remove(0, totalPacketLength);
        
        // 验证数据包
        if (validatePacket(packet)) {
            QVariantMap decodedData = decodePacket(packet);
            if (!decodedData.isEmpty()) {
                emit packetReady(decodedData);
            }
        }
    }
}

QByteArray QLinkCardiffProtocolA::calculateChecksum(const QByteArray& data) const
{
    QCryptographicHash hash(QCryptographicHash::Md5);
    hash.addData(data);
    return hash.result().left(4); // 取前4字节作为校验和
}

QByteArray QLinkCardiffProtocolA::encryptData(const QByteArray& data) const
{
    // 简单的XOR加密（实际应用中应使用更安全的加密算法）
    QByteArray encrypted = data;
    QByteArray key = m_sessionKey.toUtf8();
    
    for (int i = 0; i < encrypted.size(); ++i) {
        encrypted[i] = encrypted[i] ^ key[i % key.size()];
    }
    
    return encrypted;
}

QByteArray QLinkCardiffProtocolA::decryptData(const QByteArray& data) const
{
    // XOR解密（与加密相同）
    return encryptData(data);
}

QByteArray QLinkCardiffProtocolA::buildPacketHeader(quint8 type, quint16 length) const
{
    QByteArray header;
    QDataStream stream(&header, QIODevice::WriteOnly);
    stream.setByteOrder(QDataStream::BigEndian);
    
    // 包头标识
    stream << quint8(0xAA) << quint8(0x55);
    // 包类型
    stream << type;
    // 序列号
    stream << m_sequenceNumber;
    // 数据长度
    stream << length;
    
    return header;
}

bool QLinkCardiffProtocolA::parsePacketHeader(const QByteArray& header, quint8& type, quint16& length) const
{
    if (header.size() < 8) {
        return false;
    }
    
    QDataStream stream(header);
    stream.setByteOrder(QDataStream::BigEndian);
    
    quint8 marker1, marker2;
    quint16 sequence;
    
    stream >> marker1 >> marker2 >> type >> sequence >> length;
    
    return (marker1 == 0xAA && marker2 == 0x55);
}

QByteArray QLinkCardiffProtocolA::serializeData(const QVariantMap& data) const
{
    QJsonObject jsonObject;
    for (auto it = data.begin(); it != data.end(); ++it) {
        jsonObject[it.key()] = QJsonValue::fromVariant(it.value());
    }
    
    QJsonDocument doc(jsonObject);
    return doc.toJson(QJsonDocument::Compact);
}

QVariantMap QLinkCardiffProtocolA::deserializeData(const QByteArray& data) const
{
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        return QVariantMap();
    }
    
    return doc.object().toVariantMap();
}

void QLinkCardiffProtocolA::startHeartbeat()
{
    if (m_heartbeatEnabled && m_heartbeatTimer) {
        m_heartbeatTimer->start();
    }
}

void QLinkCardiffProtocolA::stopHeartbeat()
{
    if (m_heartbeatTimer) {
        m_heartbeatTimer->stop();
    }
}