
#include "QLinkSharedTypes.h"
#include <QUuid>
#include <QDateTime>
#include <QDebug>

QLinkSharedTypes::QLinkSharedTypes(QObject* parent)
    : QObject(parent)
{
    qDebug() << "QLinkSharedTypes created";
}

QLinkSharedTypes::~QLinkSharedTypes()
{
    qDebug() << "QLinkSharedTypes destroyed";
}

QString QLinkSharedTypes::protocolTypeToString(ProtocolType protocol)
{
    switch (protocol) {
    case SERIAL:
        return "serial";
    case BLUETOOTH:
        return "bluetooth";
    case TCP:
        return "tcp";
    case UDP:
        return "udp";
    case CUSTOM:
        return "custom";
    default:
        return "unknown";
    }
}

QLinkSharedTypes::ProtocolType QLinkSharedTypes::stringToProtocolType(const QString& protocolStr)
{
    QString lowerStr = protocolStr.toLower();
    if (lowerStr == "serial") {
        return SERIAL;
    } else if (lowerStr == "bluetooth") {
        return BLUETOOTH;
    } else if (lowerStr == "tcp") {
        return TCP;
    } else if (lowerStr == "udp") {
        return UDP;
    } else if (lowerStr == "custom") {
        return CUSTOM;
    } else {
        return SERIAL; // 默认返回串口协议
    }
}

QString QLinkSharedTypes::communicationStatusToString(CommunicationStatus status)
{
    switch (status) {
    case DISCONNECTED:
        return "disconnected";
    case CONNECTING:
        return "connecting";
    case CONNECTED:
        return "connected";
    case DISCONNECTING:
        return "disconnecting";
    case ERROR:
        return "error";
    default:
        return "unknown";
    }
}

QLinkSharedTypes::CommunicationStatus QLinkSharedTypes::stringToCommunicationStatus(const QString& statusStr)
{
    QString lowerStr = statusStr.toLower();
    if (lowerStr == "disconnected") {
        return DISCONNECTED;
    } else if (lowerStr == "connecting") {
        return CONNECTING;
    } else if (lowerStr == "connected") {
        return CONNECTED;
    } else if (lowerStr == "disconnecting") {
        return DISCONNECTING;
    } else if (lowerStr == "error") {
        return ERROR;
    } else {
        return DISCONNECTED; // 默认返回断开状态
    }
}

QString QLinkSharedTypes::dataFormatToString(DataFormat format)
{
    switch (format) {
    case ASCII:
        return "ascii";
    case HEX:
        return "hex";
    case BINARY:
        return "binary";
    case JSON:
        return "json";
    case XML:
        return "xml";
    case BASE64:
        return "base64";
    case UTF8:
        return "utf8";
    case UTF16:
        return "utf16";
    default:
        return "unknown";
    }
}

QLinkSharedTypes::DataFormat QLinkSharedTypes::stringToDataFormat(const QString& formatStr)
{
    QString lowerStr = formatStr.toLower();
    if (lowerStr == "ascii") {
        return ASCII;
    } else if (lowerStr == "hex") {
        return HEX;
    } else if (lowerStr == "binary") {
        return BINARY;
    } else if (lowerStr == "json") {
        return JSON;
    } else if (lowerStr == "xml") {
        return XML;
    } else if (lowerStr == "base64") {
        return BASE64;
    } else if (lowerStr == "utf8") {
        return UTF8;
    } else if (lowerStr == "utf16") {
        return UTF16;
    } else {
        return ASCII; // 默认返回ASCII格式
    }
}

QString QLinkSharedTypes::generateUniqueId()
{
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

QString QLinkSharedTypes::getCurrentTimestamp()
{
    return QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
}

bool QLinkSharedTypes::isValidDataFormat(const QString& format)
{
    QStringList supportedFormats = {
        "ascii", "hex", "binary", "json", "xml", "base64", "utf8", "utf16"
    };
    return supportedFormats.contains(format.toLower());
}

QLinkSharedTypes::CommunicationConfig QLinkSharedTypes::createDefaultConfig(ProtocolType protocol) const
{
    CommunicationConfig config;
    config.protocolType = protocol;
    
    switch (protocol) {
    case SERIAL:
        config.portName = "COM1";
        config.baudRate = 9600;
        config.dataBits = 8;
        config.parity = "none";
        config.stopBits = 1;
        config.flowControl = "none";
        break;
    case BLUETOOTH:
        config.deviceUuid = "";
        config.timeoutMs = 10000;
        break;
    case TCP:
        config.host = "localhost";
        config.port = 8080;
        config.timeoutMs = 5000;
        break;
    case UDP:
        config.host = "localhost";
        config.port = 8080;
        config.timeoutMs = 5000;
        break;
    case CUSTOM:
        // 自定义协议使用默认配置
        break;
    }
    
    return config;
}

QMap<int, QString> QLinkSharedTypes::initializeErrorMap()
{
    static QMap<int, QString> errorMap = {
        {1000, "连接失败"},
        {1001, "断开连接失败"},
        {1002, "发送数据失败"},
        {1003, "接收数据失败"},
        {1004, "设备未找到"},
        {1005, "设备忙"},
        {1006, "权限不足"},
        {1007, "超时"},
        {1008, "协议错误"},
        {1009, "数据格式错误"},
        {1010, "缓冲区溢出"},
        {1011, "内存不足"},
        {1012, "系统错误"},
        {1013, "配置错误"},
        {1014, "设备不可用"},
        {1015, "连接已断开"}
    };
    
    return errorMap;
}