#pragma once

#ifndef QLINKSHAREDTYPES_H
#define QLINKSHAREDTYPES_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QDateTime>
#include <QVariant>
#include <QMap>
#include <QList>

#include "QLinkShared.h"


class QLINKXTOOLBOX_SHARED_EXPORT QLinkSharedTypes : public QObject {
    Q_OBJECT

public:
    explicit QLinkSharedTypes(QObject* parent = nullptr);
    virtual ~QLinkSharedTypes();

    // 通信协议类型 - 供QML使用
    enum ProtocolType {
        SERIAL = 0,
        BLUETOOTH = 1,
        TCP = 2,
        UDP = 3,
        CUSTOM = 4
    };
    Q_ENUM(ProtocolType)

    // 通信状态枚举 - 供QML使用
    enum CommunicationStatus {
        DISCONNECTED = 0,
        CONNECTING = 1,
        CONNECTED = 2,
        DISCONNECTING = 3,
        ERROR = 4
    };
    Q_ENUM(CommunicationStatus)

    // 数据处理状态枚举 - 供QML使用
    enum ProcessingStatus {
        IDLE = 0,
        PROCESSING = 1,
        PAUSED = 2,
        ERROR_STATUS = 3,
        COMPLETED = 4
    };
    Q_ENUM(ProcessingStatus)

    // 数据格式类型 - 供QML使用
    enum DataFormat {
        ASCII = 0,
        HEX = 1,
        BINARY = 2,
        JSON = 3,
        XML = 4,
        BASE64 = 5,
        UTF8 = 6,
        UTF16 = 7
    };
    Q_ENUM(DataFormat)

    // 设备信息结构体 - 供前后端共享
    struct DeviceInfo {
        QString id;
        QString name;
        QString type;
        QString address;
        bool isAvailable;
        CommunicationStatus status;
        QDateTime lastSeen;
        QMap<QString, QVariant> properties;
        
        DeviceInfo() : 
            isAvailable(false), 
            status(DISCONNECTED) {}
        
        bool operator==(const DeviceInfo& other) const {
            return id == other.id;
        }
    };

    // 通信配置结构体 - 供前后端共享
    struct CommunicationConfig {
        ProtocolType protocolType;
        QString portName;
        int baudRate;
        int dataBits;
        QString parity;
        int stopBits;
        QString flowControl;
        QString host;
        int port;
        QString deviceUuid;
        int timeoutMs;
        int retryCount;
        bool autoReconnect;
        QMap<QString, QVariant> customParameters;
        
        CommunicationConfig() : 
            protocolType(SERIAL),
            baudRate(9600),
            dataBits(8),
            parity("none"),
            stopBits(1),
            flowControl("none"),
            port(8080),
            timeoutMs(5000),
            retryCount(3),
            autoReconnect(true) {}
    };

    // 数据包结构体 - 供前后端共享
    struct DataPacket {
        QString id;
        QByteArray rawData;
        DataFormat format;
        QDateTime timestamp;
        QString source;
        QString destination;
        int sequenceNumber;
        bool isError;
        QString errorMessage;
        QMap<QString, QVariant> metadata;
        
        DataPacket() : 
            format(ASCII),
            sequenceNumber(0),
            isError(false) {}
    };

    // 错误信息结构体 - 供前后端共享
    struct ErrorInfo {
        int code;
        QString message;
        QString source;
        QDateTime timestamp;
        QMap<QString, QVariant> context;
        
        ErrorInfo() : code(0) {}
        
        ErrorInfo(int errorCode, const QString& errorMessage, const QString& errorSource = "") :
            code(errorCode), message(errorMessage), source(errorSource), 
            timestamp(QDateTime::currentDateTime()) {}
    };

    // 类型转换方法 - 供QML使用
    Q_INVOKABLE static QString protocolTypeToString(ProtocolType protocol);
    Q_INVOKABLE static ProtocolType stringToProtocolType(const QString& protocolStr);
    
    Q_INVOKABLE static QString communicationStatusToString(CommunicationStatus status);
    Q_INVOKABLE static CommunicationStatus stringToCommunicationStatus(const QString& statusStr);
    
    Q_INVOKABLE static QString dataFormatToString(DataFormat format);
    Q_INVOKABLE static DataFormat stringToDataFormat(const QString& formatStr);

    // 工具方法 - 供前后端使用
    Q_INVOKABLE static QString generateUniqueId();
    Q_INVOKABLE static QString getCurrentTimestamp();
    Q_INVOKABLE static bool isValidDataFormat(const QString& format);

public slots:
    // 创建默认配置 - 供QML使用
    Q_INVOKABLE CommunicationConfig createDefaultConfig(ProtocolType protocol) const;

signals:
    // 类型转换信号
    void protocolTypeConverted(const QString& protocolStr);
    void communicationStatusConverted(const QString& statusStr);

private:
    // 错误代码映射
    static QMap<int, QString> initializeErrorMap();
};

// QML类型注册 - 供QML使用
Q_DECLARE_METATYPE(QLinkSharedTypes::DeviceInfo)
Q_DECLARE_METATYPE(QLinkSharedTypes::CommunicationConfig)
Q_DECLARE_METATYPE(QLinkSharedTypes::DataPacket)
Q_DECLARE_METATYPE(QLinkSharedTypes::ErrorInfo)

#endif // QLINKSHAREDTYPES_H