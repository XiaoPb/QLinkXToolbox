
#include "QLinkAppConfig.h"
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <QStandardPaths>

// ==================== 配置键常量定义 ====================

// 应用程序信息配置组
const QString QLinkAppConfig::ConfigKeys::APP_VERSION = "app/version";
const QString QLinkAppConfig::ConfigKeys::APP_NAME = "app/name";
const QString QLinkAppConfig::ConfigKeys::ORGANIZATION_NAME = "app/organization";
const QString QLinkAppConfig::ConfigKeys::ORGANIZATION_DOMAIN = "app/domain";
const QString QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION = "app/protocolVersion";

// 用户界面配置组
const QString QLinkAppConfig::ConfigKeys::WINDOW_GEOMETRY = "window/geometry";
const QString QLinkAppConfig::ConfigKeys::WINDOW_STATE = "window/state";
const QString QLinkAppConfig::ConfigKeys::RECENT_FILES = "window/recentFiles";

// 主题和外观配置组
const QString QLinkAppConfig::ConfigKeys::THEME_NAME = "ui/theme";
const QString QLinkAppConfig::ConfigKeys::LANGUAGE = "ui/language";
const QString QLinkAppConfig::ConfigKeys::FONT_SIZE = "ui/fontSize";
const QString QLinkAppConfig::ConfigKeys::FONT_FAMILY = "ui/fontFamily";
const QString QLinkAppConfig::ConfigKeys::DARK_MODE = "ui/darkMode";

// 日志配置组
const QString QLinkAppConfig::ConfigKeys::LOG_LEVEL = "log/level";
const QString QLinkAppConfig::ConfigKeys::LOG_FILE_PATH = "log/filePath";
const QString QLinkAppConfig::ConfigKeys::LOG_MAX_SIZE = "log/maxSize";
const QString QLinkAppConfig::ConfigKeys::LOG_CONSOLE_OUTPUT = "log/consoleOutput";
const QString QLinkAppConfig::ConfigKeys::LOG_FILE_OUTPUT = "log/fileOutput";

// 数据管理配置组
const QString QLinkAppConfig::ConfigKeys::DATA_SAVE_PATH = "data/savePath";
const QString QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT = "data/saveFormat";
const QString QLinkAppConfig::ConfigKeys::DATA_SAMPLING_RATE = "data/samplingRate";
const QString QLinkAppConfig::ConfigKeys::DATA_BUFFER_SIZE = "data/bufferSize";
const QString QLinkAppConfig::ConfigKeys::DATA_COMPRESSION = "data/compression";
const QString QLinkAppConfig::ConfigKeys::DATA_AUTO_SAVE_INTERVAL = "data/autoSaveInterval";

// 串口通信配置组
const QString QLinkAppConfig::ConfigKeys::SERIAL_PORT_NAME = "communication/serial/portName";
const QString QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE = "communication/serial/baudRate";
const QString QLinkAppConfig::ConfigKeys::SERIAL_DATA_BITS = "communication/serial/dataBits";
const QString QLinkAppConfig::ConfigKeys::SERIAL_STOP_BITS = "communication/serial/stopBits";
const QString QLinkAppConfig::ConfigKeys::SERIAL_PARITY = "communication/serial/parity";
const QString QLinkAppConfig::ConfigKeys::SERIAL_FLOW_CONTROL = "communication/serial/flowControl";
const QString QLinkAppConfig::ConfigKeys::SERIAL_READ_TIMEOUT = "communication/serial/readTimeout";
const QString QLinkAppConfig::ConfigKeys::SERIAL_WRITE_TIMEOUT = "communication/serial/writeTimeout";

// 蓝牙通信配置组
const QString QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_ADDRESS = "communication/bluetooth/deviceAddress";
const QString QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_NAME = "communication/bluetooth/deviceName";
const QString QLinkAppConfig::ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID = "communication/bluetooth/txCharacteristicUuid";
const QString QLinkAppConfig::ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID = "communication/bluetooth/rxCharacteristicUuid";
const QString QLinkAppConfig::ConfigKeys::BLUETOOTH_CONNECT_TIMEOUT = "communication/bluetooth/connectTimeout";

// TCP通信配置组
const QString QLinkAppConfig::ConfigKeys::TCP_SERVER_ADDRESS = "communication/tcp/serverAddress";
const QString QLinkAppConfig::ConfigKeys::TCP_SERVER_PORT = "communication/tcp/serverPort";
const QString QLinkAppConfig::ConfigKeys::TCP_CONNECT_TIMEOUT = "communication/tcp/connectTimeout";
const QString QLinkAppConfig::ConfigKeys::TCP_READ_TIMEOUT = "communication/tcp/readTimeout";
const QString QLinkAppConfig::ConfigKeys::TCP_WRITE_TIMEOUT = "communication/tcp/writeTimeout";

// UDP通信配置组
const QString QLinkAppConfig::ConfigKeys::UDP_LOCAL_PORT = "communication/udp/localPort";
const QString QLinkAppConfig::ConfigKeys::UDP_REMOTE_ADDRESS = "communication/udp/remoteAddress";
const QString QLinkAppConfig::ConfigKeys::UDP_REMOTE_PORT = "communication/udp/remotePort";

// 通用通信配置组
const QString QLinkAppConfig::ConfigKeys::COMM_RETRY_COUNT = "communication/retryCount";
const QString QLinkAppConfig::ConfigKeys::COMM_RETRY_INTERVAL = "communication/retryInterval";
const QString QLinkAppConfig::ConfigKeys::COMM_AUTO_RECONNECT = "communication/autoReconnect";

QLinkAppConfig::QLinkAppConfig(QObject* parent)
    : QObject(parent)
    , m_settings(nullptr)
    , m_modified(false)
{
    initializeDefaults();
    m_configFile = getDefaultConfigFile();
    m_settings = new YamlConfig(m_configFile, YamlConfig::NativeFormat, this);
    setupConnections();
    
    // 应用默认值到配置设置中
    setValues(m_defaults);
    
    // 加载文件配置，这会覆盖默认值
    loadFromFile();
}

QLinkAppConfig::QLinkAppConfig(const QString& configFile, QObject* parent)
    : QObject(parent)
    , m_settings(nullptr)
    , m_modified(false)
    , m_configFile(configFile)
{
    initializeDefaults();
    m_settings = new YamlConfig(m_configFile, YamlConfig::NativeFormat, this);
    setupConnections();
    
    // 应用默认值到配置设置中
    setValues(m_defaults);
    
    // 加载文件配置，这会覆盖默认值
    loadFromFile();
}

QLinkAppConfig::~QLinkAppConfig()
{
    if (m_modified) {
        saveToFile();
    }
}

void QLinkAppConfig::setValue(const QString& key, const QVariant& value)
{
    if (m_settings->value(key) != value) {
        m_settings->setValue(key, value);
        m_modified = true;
        emit valueChanged(key, value);
    }
}

QVariant QLinkAppConfig::value(const QString& key, const QVariant& defaultValue) const
{
    return m_settings->value(key, defaultValue);
}

bool QLinkAppConfig::contains(const QString& key) const
{
    return m_settings->contains(key);
}

void QLinkAppConfig::remove(const QString& key)
{
    if (m_settings->contains(key)) {
        m_settings->remove(key);
        m_modified = true;
        emit valueChanged(key, QVariant());
    }
}

void QLinkAppConfig::clear()
{
    m_settings->clear();
    m_modified = true;
}

void QLinkAppConfig::setValues(const QVariantMap& values)
{
    for (auto it = values.begin(); it != values.end(); ++it) {
        setValue(it.key(), it.value());
    }
}

QVariantMap QLinkAppConfig::getAllValues() const
{
    QVariantMap result;
    QStringList keys = m_settings->allKeys();
    for (const QString& key : keys) {
        result[key] = m_settings->value(key);
    }
    return result;
}

QString QLinkAppConfig::getString(const QString& key, const QString& defaultValue) const
{
    return value(key, defaultValue).toString();
}

int QLinkAppConfig::getInt(const QString& key, int defaultValue) const
{
    return value(key, defaultValue).toInt();
}

double QLinkAppConfig::getDouble(const QString& key, double defaultValue) const
{
    return value(key, defaultValue).toDouble();
}

bool QLinkAppConfig::getBool(const QString& key, bool defaultValue) const
{
    return value(key, defaultValue).toBool();
}

bool QLinkAppConfig::loadFromFile(const QString& filename)
{
    QString targetFile = filename.isEmpty() ? m_configFile : filename;
    
    // 检查文件是否存在
    if (!QFile::exists(targetFile)) {
        qWarning() << "配置文件不存在，将使用默认配置:" << targetFile;
        // 文件不存在时，使用默认配置
        resetToDefaults();
        m_modified = false;
        emit configLoaded();
        return true;
    }
    
    if (!filename.isEmpty()) {
        m_configFile = filename;
        delete m_settings;
        m_settings = new YamlConfig(m_configFile, YamlConfig::NativeFormat, this);
    }
    
    // 使用 YamlConfig 的 sync() 方法进行加载
    m_settings->sync();
    
    m_modified = false;
    emit configLoaded();
    return true;
}

bool QLinkAppConfig::saveToFile(const QString& filename)
{
    QString targetFile = filename.isEmpty() ? m_configFile : filename;
    
    // 确保目标目录存在
    QFileInfo fileInfo(targetFile);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            qWarning() << "无法创建配置目录:" << dir.absolutePath();
            return false;
        }
    }
    
    if (!filename.isEmpty()) {
        m_configFile = filename;
        delete m_settings;
        m_settings = new YamlConfig(m_configFile, YamlConfig::NativeFormat, this);
    }
    
    // 确保有配置值需要保存
    if (m_settings->allKeys().isEmpty()) {
        qDebug() << "配置为空，设置默认值";
        // 如果没有配置值，设置默认值
        setValues(m_defaults);
    }
    qDebug() << "配置包含" << m_settings->allKeys().size() << "个键";


    
    qDebug() << "开始保存配置到文件:" << targetFile;
    // 使用 YamlConfig 的 sync() 方法进行保存
    m_settings->sync();
    qDebug() << "配置保存完成";
    
    m_modified = false;
    emit configSaved();
    return true;
}

bool QLinkAppConfig::isModified() const
{
    return m_modified;
}

bool QLinkAppConfig::validateConfig() const
{
    QStringList errors = getValidationErrors();
    if (!errors.isEmpty()) {
        // 在const成员函数中不能直接emit信号，需要转换为非const
        const_cast<QLinkAppConfig*>(this)->validationError(errors);
        return false;
    }
    return true;
}

QStringList QLinkAppConfig::getValidationErrors() const
{
    QStringList errors;
    
    // 验证必要的配置项
    if (getString(ConfigKeys::APP_NAME).isEmpty()) {
        errors.append("应用程序名称不能为空");
    }
    
    if (getInt(ConfigKeys::DATA_SAMPLING_RATE) <= 0) {
        errors.append("数据采样率必须大于0");
    }
    
    if (getInt(ConfigKeys::DATA_BUFFER_SIZE) <= 0) {
        errors.append("数据缓冲区大小必须大于0");
    }
    
    return errors;
}

void QLinkAppConfig::resetToDefaults()
{
    clear();
    setValues(m_defaults);
    m_modified = true;
}

void QLinkAppConfig::setDefaults(const QVariantMap& defaults)
{
    m_defaults = defaults;
}

QVariantMap QLinkAppConfig::getDefaults() const
{
    return m_defaults;
}

QString QLinkAppConfig::getConfigFilePath() const
{
    return m_configFile;
}

void QLinkAppConfig::setConfigFilePath(const QString& filePath)
{
    if (m_configFile != filePath) {
        m_configFile = filePath;
        loadFromFile();
    }
}

void QLinkAppConfig::save()
{
    saveToFile();
}

void QLinkAppConfig::reload()
{
    loadFromFile();
}

void QLinkAppConfig::reset()
{
    resetToDefaults();
}

void QLinkAppConfig::initializeDefaults()
{
    // ==================== 应用程序信息配置组默认值 ====================
    m_defaults[ConfigKeys::APP_VERSION] = "1.0.0";
    m_defaults[ConfigKeys::APP_NAME] = "QLinkX Toolbox";
    m_defaults[ConfigKeys::ORGANIZATION_NAME] = "QLinkX";
    m_defaults[ConfigKeys::ORGANIZATION_DOMAIN] = "qlinkx.com";
    m_defaults[ConfigKeys::PROTOCOL_VERSION] = "1.0";
    
    // ==================== 用户界面配置组默认值 ====================
    m_defaults[ConfigKeys::WINDOW_GEOMETRY] = QByteArray();
    m_defaults[ConfigKeys::WINDOW_STATE] = QByteArray();
    m_defaults[ConfigKeys::RECENT_FILES] = QStringList();
    
    // ==================== 主题和外观配置组默认值 ====================
    m_defaults[ConfigKeys::THEME_NAME] = "default";
    m_defaults[ConfigKeys::LANGUAGE] = "zh_CN";
    m_defaults[ConfigKeys::FONT_SIZE] = 12;
    m_defaults[ConfigKeys::FONT_FAMILY] = "Microsoft YaHei";
    m_defaults[ConfigKeys::DARK_MODE] = false;
    
    // ==================== 日志配置组默认值 ====================
    m_defaults[ConfigKeys::LOG_LEVEL] = "INFO";
    m_defaults[ConfigKeys::LOG_FILE_PATH] = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/logs";
    m_defaults[ConfigKeys::LOG_MAX_SIZE] = 10485760; // 10MB
    m_defaults[ConfigKeys::LOG_CONSOLE_OUTPUT] = true;
    m_defaults[ConfigKeys::LOG_FILE_OUTPUT] = true;
    
    // ==================== 数据管理配置组默认值 ====================
    m_defaults[ConfigKeys::DATA_SAVE_PATH] = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/QLinkX";
    m_defaults[ConfigKeys::DATA_SAVE_FORMAT] = "JSON";
    m_defaults[ConfigKeys::DATA_SAMPLING_RATE] = 1000;
    m_defaults[ConfigKeys::DATA_BUFFER_SIZE] = 1024;
    m_defaults[ConfigKeys::DATA_COMPRESSION] = false;
    m_defaults[ConfigKeys::DATA_AUTO_SAVE_INTERVAL] = 60; // 60秒
    
    // ==================== 串口通信配置组默认值 ====================
    m_defaults[ConfigKeys::SERIAL_PORT_NAME] = "COM1";
    m_defaults[ConfigKeys::SERIAL_BAUD_RATE] = 9600;
    m_defaults[ConfigKeys::SERIAL_DATA_BITS] = 8;
    m_defaults[ConfigKeys::SERIAL_STOP_BITS] = 1;
    m_defaults[ConfigKeys::SERIAL_PARITY] = "None";
    m_defaults[ConfigKeys::SERIAL_FLOW_CONTROL] = "None";
    m_defaults[ConfigKeys::SERIAL_READ_TIMEOUT] = 5000; // 5秒
    m_defaults[ConfigKeys::SERIAL_WRITE_TIMEOUT] = 5000; // 5秒
    
    // ==================== 蓝牙通信配置组默认值 ====================
    m_defaults[ConfigKeys::BLUETOOTH_DEVICE_ADDRESS] = "";
    m_defaults[ConfigKeys::BLUETOOTH_DEVICE_NAME] = "";
    m_defaults[ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID] = "{00001101-0000-1000-8000-00805F9B34FB}";
    m_defaults[ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID] = "{00002902-0000-1000-8000-00805F9B34FB}";
    m_defaults[ConfigKeys::BLUETOOTH_CONNECT_TIMEOUT] = 10000; // 10秒
    
    // ==================== TCP通信配置组默认值 ====================
    m_defaults[ConfigKeys::TCP_SERVER_ADDRESS] = "127.0.0.1";
    m_defaults[ConfigKeys::TCP_SERVER_PORT] = 8080;
    m_defaults[ConfigKeys::TCP_CONNECT_TIMEOUT] = 10000; // 10秒
    m_defaults[ConfigKeys::TCP_READ_TIMEOUT] = 30000; // 30秒
    m_defaults[ConfigKeys::TCP_WRITE_TIMEOUT] = 30000; // 30秒
    
    // ==================== UDP通信配置组默认值 ====================
    m_defaults[ConfigKeys::UDP_LOCAL_PORT] = 8888;
    m_defaults[ConfigKeys::UDP_REMOTE_ADDRESS] = "127.0.0.1";
    m_defaults[ConfigKeys::UDP_REMOTE_PORT] = 9999;
    
    // ==================== 通用通信配置组默认值 ====================
    m_defaults[ConfigKeys::COMM_RETRY_COUNT] = 3;
    m_defaults[ConfigKeys::COMM_RETRY_INTERVAL] = 1000; // 1秒
    m_defaults[ConfigKeys::COMM_AUTO_RECONNECT] = true;
}

void QLinkAppConfig::setupConnections()
{
    // 可以在这里设置与其他对象的连接
}

QString QLinkAppConfig::getDefaultConfigFile() const
{
    QString appName = QCoreApplication::applicationName();
    if (appName.isEmpty()) {
        appName = "QLinkXToolbox";
    }
    
    QString configDir = QStandardPaths::writableLocation(QStandardPaths::AppConfigLocation);
    if (configDir.isEmpty()) {
        configDir = QDir::currentPath() + "/config";
    }
    
    QDir dir(configDir);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    
    return dir.filePath(appName + ".yaml");
}
