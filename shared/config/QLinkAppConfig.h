#pragma once

#ifndef QLINKAPPCONFIG_H
#define QLINKAPPCONFIG_H

#include <QObject>
#include <QVariantMap>
#include <QString>
#include "QLinkShared.h"
#include "YamlConfig.h"


/**
 * @brief 应用程序配置管理类
 * 
 * 提供统一的配置管理功能，支持：
 * - 配置项的增删改查
 * - 配置持久化到文件
 * - 配置变更通知
 * - 默认值管理
 */
class QLINKXTOOLBOX_SHARED_EXPORT QLinkAppConfig : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 配置项键值常量
     * 
     * 按照功能模块进行分组，便于管理和维护
     */
    struct ConfigKeys {
        // ==================== 应用程序信息配置组 ====================
        /** @brief 应用程序版本号 */
        static const QString APP_VERSION;
        /** @brief 应用程序名称 */
        static const QString APP_NAME;
        /** @brief 组织名称 */
        static const QString ORGANIZATION_NAME;
        /** @brief 组织域名 */
        static const QString ORGANIZATION_DOMAIN;
        /** @brief 协议版本号 */
        static const QString PROTOCOL_VERSION;
        
        // ==================== 用户界面配置组 ====================
        /** @brief 窗口几何信息 */
        static const QString WINDOW_GEOMETRY;
        /** @brief 窗口状态 */
        static const QString WINDOW_STATE;
        /** @brief 最近打开的文件列表 */
        static const QString RECENT_FILES;
        
        // ==================== 主题和外观配置组 ====================
        /** @brief 主题名称 */
        static const QString THEME_NAME;
        /** @brief 语言设置 */
        static const QString LANGUAGE;
        /** @brief 字体大小 */
        static const QString FONT_SIZE;
        /** @brief 字体家族 */
        static const QString FONT_FAMILY;
        /** @brief 是否启用深色模式 */
        static const QString DARK_MODE;
        
        // ==================== 日志配置组 ====================
        /** @brief 日志级别 (DEBUG, INFO, WARNING, ERROR, CRITICAL) */
        static const QString LOG_LEVEL;
        /** @brief 日志文件保存路径 */
        static const QString LOG_FILE_PATH;
        /** @brief 日志文件最大大小 (字节) */
        static const QString LOG_MAX_SIZE;
        /** @brief 是否启用控制台日志输出 */
        static const QString LOG_CONSOLE_OUTPUT;
        /** @brief 是否启用文件日志输出 */
        static const QString LOG_FILE_OUTPUT;
        
        // ==================== 数据管理配置组 ====================
        /** @brief 数据保存路径 */
        static const QString DATA_SAVE_PATH;
        /** @brief 数据保存格式 (JSON, CSV, BINARY, XML) */
        static const QString DATA_SAVE_FORMAT;
        /** @brief 数据采样率 (Hz) */
        static const QString DATA_SAMPLING_RATE;
        /** @brief 数据缓冲区大小 */
        static const QString DATA_BUFFER_SIZE;
        /** @brief 是否启用数据压缩 */
        static const QString DATA_COMPRESSION;
        /** @brief 数据自动保存间隔 (秒) */
        static const QString DATA_AUTO_SAVE_INTERVAL;
        
        // ==================== 串口通信配置组 ====================
        /** @brief 串口端口名称 */
        static const QString SERIAL_PORT_NAME;
        /** @brief 串口波特率 */
        static const QString SERIAL_BAUD_RATE;
        /** @brief 串口数据位 */
        static const QString SERIAL_DATA_BITS;
        /** @brief 串口停止位 */
        static const QString SERIAL_STOP_BITS;
        /** @brief 串口校验位 */
        static const QString SERIAL_PARITY;
        /** @brief 串口流控制 */
        static const QString SERIAL_FLOW_CONTROL;
        /** @brief 串口读取超时 (毫秒) */
        static const QString SERIAL_READ_TIMEOUT;
        /** @brief 串口写入超时 (毫秒) */
        static const QString SERIAL_WRITE_TIMEOUT;
        
        // ==================== 蓝牙通信配置组 ====================
        /** @brief 蓝牙设备地址 */
        static const QString BLUETOOTH_DEVICE_ADDRESS;
        /** @brief 蓝牙设备名称 */
        static const QString BLUETOOTH_DEVICE_NAME;
        /** @brief 蓝牙TX特征UUID (发送数据) */
        static const QString BLUETOOTH_TX_CHARACTERISTIC_UUID;
        /** @brief 蓝牙RX特征UUID (接收数据) */
        static const QString BLUETOOTH_RX_CHARACTERISTIC_UUID;
        /** @brief 蓝牙连接超时 (毫秒) */
        static const QString BLUETOOTH_CONNECT_TIMEOUT;
        
        // ==================== TCP通信配置组 ====================
        /** @brief TCP服务器地址 */
        static const QString TCP_SERVER_ADDRESS;
        /** @brief TCP服务器端口 */
        static const QString TCP_SERVER_PORT;
        /** @brief TCP连接超时 (毫秒) */
        static const QString TCP_CONNECT_TIMEOUT;
        /** @brief TCP读取超时 (毫秒) */
        static const QString TCP_READ_TIMEOUT;
        /** @brief TCP写入超时 (毫秒) */
        static const QString TCP_WRITE_TIMEOUT;
        
        // ==================== UDP通信配置组 ====================
        /** @brief UDP本地端口 */
        static const QString UDP_LOCAL_PORT;
        /** @brief UDP远程地址 */
        static const QString UDP_REMOTE_ADDRESS;
        /** @brief UDP远程端口 */
        static const QString UDP_REMOTE_PORT;
        
        // ==================== 通用通信配置组 ====================
        /** @brief 通信重试次数 */
        static const QString COMM_RETRY_COUNT;
        /** @brief 通信重试间隔 (毫秒) */
        static const QString COMM_RETRY_INTERVAL;
        /** @brief 是否启用自动重连 */
        static const QString COMM_AUTO_RECONNECT;
    };

    explicit QLinkAppConfig(QObject* parent = nullptr);
    explicit QLinkAppConfig(const QString& configFile, QObject* parent = nullptr);
    virtual ~QLinkAppConfig();

    // 基本配置操作
    void setValue(const QString& key, const QVariant& value);
    QVariant value(const QString& key, const QVariant& defaultValue = QVariant()) const;
    bool contains(const QString& key) const;
    void remove(const QString& key);
    void clear();
    
    // 批量操作
    void setValues(const QVariantMap& values);
    QVariantMap getAllValues() const;
    
    // 类型安全的便捷方法
    QString getString(const QString& key, const QString& defaultValue = "") const;
    int getInt(const QString& key, int defaultValue = 0) const;
    double getDouble(const QString& key, double defaultValue = 0.0) const;
    bool getBool(const QString& key, bool defaultValue = false) const;
    
    // 配置持久化
    bool loadFromFile(const QString& filename = QString());
    bool saveToFile(const QString& filename = QString());
    bool isModified() const;
    
    // 配置验证
    bool validateConfig() const;
    QStringList getValidationErrors() const;
    
    // 配置管理
    void resetToDefaults();
    void setDefaults(const QVariantMap& defaults);
    QVariantMap getDefaults() const;
    
    // 文件操作
    QString getConfigFilePath() const;
    void setConfigFilePath(const QString& filePath);

public slots:
    /**
     * @brief 立即保存配置到文件
     */
    void save();
    
    /**
     * @brief 重新加载配置
     */
    void reload();
    
    /**
     * @brief 重置为默认值
     */
    void reset();

signals:
    /**
     * @brief 配置项值改变信号
     * @param key 配置项键
     * @param value 新值
     */
    void valueChanged(const QString& key, const QVariant& value);
    
    /**
     * @brief 配置已保存信号
     */
    void configSaved();
    
    /**
     * @brief 配置已加载信号
     */
    void configLoaded();
    
    /**
     * @brief 配置验证错误信号
     * @param errors 错误列表
     */
    void validationError(const QStringList& errors);

private:
    void initializeDefaults();
    void setupConnections();
    QString getDefaultConfigFile() const;
    
private:
    YamlConfig* m_settings;         // YAML配置对象
    QVariantMap m_defaults;         // 默认值配置
    bool m_modified;                // 配置是否已修改
    QString m_configFile;           // 配置文件路径
    
    // 禁用拷贝和赋值
    QLinkAppConfig(const QLinkAppConfig&) = delete;
    QLinkAppConfig& operator=(const QLinkAppConfig&) = delete;
};

#endif // QLINKAPPCONFIG_H