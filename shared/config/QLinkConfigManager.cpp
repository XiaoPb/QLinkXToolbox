
#include "QLinkConfigManager.h"
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QDateTime>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QStandardPaths>

QLinkConfigManager::QLinkConfigManager(QObject* parent)
    : QObject(parent)
    , m_config(new QLinkAppConfig(this))
    , m_configVersion("1.0.0")
{
    initializeDefaultGroups();
    initializeDefaultTemplates();
}

QLinkConfigManager::QLinkConfigManager(const QString& configFile, QObject* parent)
    : QObject(parent)
    , m_config(new QLinkAppConfig(configFile, this))
    , m_configVersion("1.0.0")
{
    initializeDefaultGroups();
    initializeDefaultTemplates();
}

QLinkConfigManager::QLinkConfigManager(QLinkAppConfig* config, QObject* parent)
    : QObject(parent)
    , m_config(config)
    , m_configVersion("1.0.0")
{
    if (!m_config) {
        m_config = new QLinkAppConfig(this);
    }
    
    initializeDefaultGroups();
    initializeDefaultTemplates();
}

QLinkConfigManager::~QLinkConfigManager()
{
    // 如果m_config是我们创建的，它会被Qt自动删除
    // 如果m_config是外部传入的，由外部管理生命周期
}

void QLinkConfigManager::addConfigGroup(const ConfigGroup& group)
{
    if (isValidGroupName(group.name) && !m_configGroups.contains(group.name)) {
        m_configGroups[group.name] = group;
        emit configGroupAdded(group.name);
    }
}

void QLinkConfigManager::removeConfigGroup(const QString& groupName)
{
    if (m_configGroups.contains(groupName)) {
        m_configGroups.remove(groupName);
        emit configGroupRemoved(groupName);
    }
}

QList<QLinkConfigManager::ConfigGroup> QLinkConfigManager::getConfigGroups() const
{
    return m_configGroups.values();
}

QLinkConfigManager::ConfigGroup QLinkConfigManager::getConfigGroup(const QString& groupName) const
{
    return m_configGroups.value(groupName, ConfigGroup(groupName));
}

void QLinkConfigManager::addConfigTemplate(const ConfigTemplate& configTemplate)
{
    if (isValidTemplateName(configTemplate.name) && !m_configTemplates.contains(configTemplate.name)) {
        m_configTemplates[configTemplate.name] = configTemplate;
    }
}

void QLinkConfigManager::removeConfigTemplate(const QString& templateName)
{
    m_configTemplates.remove(templateName);
}

void QLinkConfigManager::applyTemplate(const QString& templateName)
{
    if (m_configTemplates.contains(templateName)) {
        const ConfigTemplate& configTemplate = m_configTemplates[templateName];
        m_config->setValues(configTemplate.values);
        emit configTemplateApplied(templateName);
    }
}

QList<QLinkConfigManager::ConfigTemplate> QLinkConfigManager::getConfigTemplates() const
{
    return m_configTemplates.values();
}

void QLinkConfigManager::setGroupValues(const QString& groupName, const QVariantMap& values)
{
    if (m_configGroups.contains(groupName)) {
        const ConfigGroup& group = m_configGroups[groupName];
        for (auto it = values.begin(); it != values.end(); ++it) {
            if (group.keys.contains(it.key())) {
                m_config->setValue(it.key(), it.value());
            }
        }
    }
}

QVariantMap QLinkConfigManager::getGroupValues(const QString& groupName) const
{
    QVariantMap result;
    if (m_configGroups.contains(groupName)) {
        const ConfigGroup& group = m_configGroups[groupName];
        for (const QString& key : group.keys) {
            if (m_config->contains(key)) {
                result[key] = m_config->value(key);
            }
        }
    }
    return result;
}

bool QLinkConfigManager::validateGroup(const QString& groupName) const
{
    if (!m_configGroups.contains(groupName)) {
        return false;
    }
    
    const ConfigGroup& group = m_configGroups[groupName];
    for (const QString& key : group.keys) {
        if (!m_config->contains(key)) {
            return false;
        }
    }
    
    return true;
}

void QLinkConfigManager::repairGroup(const QString& groupName)
{
    if (!m_configGroups.contains(groupName)) {
        return;
    }
    
    const ConfigGroup& group = m_configGroups[groupName];
    QVariantMap defaults = m_config->getDefaults();
    
    for (const QString& key : group.keys) {
        if (!m_config->contains(key) && defaults.contains(key)) {
            m_config->setValue(key, defaults[key]);
        }
    }
}

bool QLinkConfigManager::backupConfig(const QString& backupPath)
{
    QString backupFile = backupPath;
    if (backupFile.isEmpty()) {
        backupFile = generateBackupFileName();
    }
    
    QFile file(backupFile);
    if (!file.open(QIODevice::WriteOnly)) {
        return false;
    }
    
    // 创建备份数据
    QJsonObject backupData;
    backupData["version"] = m_configVersion;
    backupData["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    backupData["config"] = QJsonObject::fromVariantMap(m_config->getAllValues());
    
    QJsonDocument doc(backupData);
    file.write(doc.toJson());
    file.close();
    
    emit configBackupCreated(backupFile);
    return true;
}

bool QLinkConfigManager::restoreConfig(const QString& backupPath)
{
    QFile file(backupPath);
    if (!file.open(QIODevice::ReadOnly)) {
        return false;
    }
    
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();
    
    if (doc.isNull()) {
        return false;
    }
    
    QJsonObject backupData = doc.object();
    QVariantMap configValues = backupData["config"].toObject().toVariantMap();
    
    m_config->setValues(configValues);
    m_config->save();
    
    emit configRestored(backupPath);
    return true;
}

QList<QString> QLinkConfigManager::getAvailableBackups() const
{
    QList<QString> backups;
    QString backupDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/backups";
    QDir dir(backupDir);
    
    if (dir.exists()) {
        QStringList filters;
        filters << "*.json";
        backups = dir.entryList(filters, QDir::Files, QDir::Time);
        
        // 添加完整路径
        for (QString& backup : backups) {
            backup = dir.filePath(backup);
        }
    }
    
    return backups;
}

void QLinkConfigManager::setConfigVersion(const QString& version)
{
    m_configVersion = version;
}

QString QLinkConfigManager::getConfigVersion() const
{
    return m_configVersion;
}

bool QLinkConfigManager::isConfigCompatible(const QString& requiredVersion) const
{
    // 简单的版本兼容性检查
    // 实际项目中可能需要更复杂的版本比较逻辑
    return true; //m_configVersion == requiredVersion;
}

bool QLinkConfigManager::migrateConfig(const QString& fromVersion, const QString& toVersion)
{
    // 简单的配置迁移逻辑
    // 实际项目中可能需要根据版本差异进行复杂的迁移
    
    if (fromVersion == "1.0.0" && toVersion == "1.1.0") {
        // 示例：从1.0.0迁移到1.1.0
        // 添加新的配置项或修改现有配置项
        m_config->setValue("new_feature/enabled", true);
    }
    
    m_configVersion = toVersion;
    m_config->save();
    
    emit configMigrated(fromVersion, toVersion);
    return true;
}

int QLinkConfigManager::getConfigCount() const
{
    return m_config->getAllValues().count();
}

int QLinkConfigManager::getGroupCount() const
{
    return m_configGroups.count();
}

int QLinkConfigManager::getTemplateCount() const
{
    return m_configTemplates.count();
}

QLinkAppConfig* QLinkConfigManager::getConfig() const
{
    return m_config;
}

void QLinkConfigManager::setConfig(QLinkAppConfig* config)
{
    if (m_config && m_config->parent() == this) {
        delete m_config;
    }
    m_config = config;
}

void QLinkConfigManager::saveAll()
{
    m_config->save();
}

void QLinkConfigManager::reloadAll()
{
    m_config->reload();
}

void QLinkConfigManager::resetAll()
{
    m_config->reset();
}

bool QLinkConfigManager::exportConfig(const QString& filename)
{
    return backupConfig(filename);
}

bool QLinkConfigManager::importConfig(const QString& filename)
{
    return restoreConfig(filename);
}

void QLinkConfigManager::initializeDefaultGroups()
{
    // ==================== 应用程序信息配置组 ====================
    ConfigGroup appInfoGroup("ApplicationInfo", "应用程序信息配置");
    appInfoGroup.keys << QLinkAppConfig::ConfigKeys::APP_VERSION
                      << QLinkAppConfig::ConfigKeys::APP_NAME
                      << QLinkAppConfig::ConfigKeys::ORGANIZATION_NAME
                      << QLinkAppConfig::ConfigKeys::ORGANIZATION_DOMAIN
                      << QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION;
    addConfigGroup(appInfoGroup);
    
    // ==================== 用户界面配置组 ====================
    ConfigGroup uiGroup("UserInterface", "用户界面配置");
    uiGroup.keys << QLinkAppConfig::ConfigKeys::WINDOW_GEOMETRY
                 << QLinkAppConfig::ConfigKeys::WINDOW_STATE
                 << QLinkAppConfig::ConfigKeys::RECENT_FILES;
    addConfigGroup(uiGroup);
    
    // ==================== 主题和外观配置组 ====================
    ConfigGroup themeGroup("ThemeAndAppearance", "主题和外观配置");
    themeGroup.keys << QLinkAppConfig::ConfigKeys::THEME_NAME
                    << QLinkAppConfig::ConfigKeys::LANGUAGE
                    << QLinkAppConfig::ConfigKeys::FONT_SIZE
                    << QLinkAppConfig::ConfigKeys::FONT_FAMILY
                    << QLinkAppConfig::ConfigKeys::DARK_MODE;
    addConfigGroup(themeGroup);
    
    // ==================== 日志配置组 ====================
    ConfigGroup logGroup("Logging", "日志配置");
    logGroup.keys << QLinkAppConfig::ConfigKeys::LOG_LEVEL
                  << QLinkAppConfig::ConfigKeys::LOG_FILE_PATH
                  << QLinkAppConfig::ConfigKeys::LOG_MAX_SIZE
                  << QLinkAppConfig::ConfigKeys::LOG_CONSOLE_OUTPUT
                  << QLinkAppConfig::ConfigKeys::LOG_FILE_OUTPUT;
    addConfigGroup(logGroup);
    
    // ==================== 数据管理配置组 ====================
    ConfigGroup dataGroup("DataManagement", "数据管理配置");
    dataGroup.keys << QLinkAppConfig::ConfigKeys::DATA_SAVE_PATH
                   << QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT
                   << QLinkAppConfig::ConfigKeys::DATA_SAMPLING_RATE
                   << QLinkAppConfig::ConfigKeys::DATA_BUFFER_SIZE
                   << QLinkAppConfig::ConfigKeys::DATA_COMPRESSION
                   << QLinkAppConfig::ConfigKeys::DATA_AUTO_SAVE_INTERVAL;
    addConfigGroup(dataGroup);
    
    // ==================== 串口通信配置组 ====================
    ConfigGroup serialGroup("SerialCommunication", "串口通信配置");
    serialGroup.keys << QLinkAppConfig::ConfigKeys::SERIAL_PORT_NAME
                     << QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE
                     << QLinkAppConfig::ConfigKeys::SERIAL_DATA_BITS
                     << QLinkAppConfig::ConfigKeys::SERIAL_STOP_BITS
                     << QLinkAppConfig::ConfigKeys::SERIAL_PARITY
                     << QLinkAppConfig::ConfigKeys::SERIAL_FLOW_CONTROL
                     << QLinkAppConfig::ConfigKeys::SERIAL_READ_TIMEOUT
                     << QLinkAppConfig::ConfigKeys::SERIAL_WRITE_TIMEOUT;
    addConfigGroup(serialGroup);
    
    // ==================== 蓝牙通信配置组 ====================
    ConfigGroup bluetoothGroup("BluetoothCommunication", "蓝牙通信配置");
    bluetoothGroup.keys << QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_ADDRESS
                        << QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_NAME
                        << QLinkAppConfig::ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID
                        << QLinkAppConfig::ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID
                        << QLinkAppConfig::ConfigKeys::BLUETOOTH_CONNECT_TIMEOUT;
    addConfigGroup(bluetoothGroup);
    
    // ==================== TCP通信配置组 ====================
    ConfigGroup tcpGroup("TCPCommunication", "TCP通信配置");
    tcpGroup.keys << QLinkAppConfig::ConfigKeys::TCP_SERVER_ADDRESS
                  << QLinkAppConfig::ConfigKeys::TCP_SERVER_PORT
                  << QLinkAppConfig::ConfigKeys::TCP_CONNECT_TIMEOUT
                  << QLinkAppConfig::ConfigKeys::TCP_READ_TIMEOUT
                  << QLinkAppConfig::ConfigKeys::TCP_WRITE_TIMEOUT;
    addConfigGroup(tcpGroup);
    
    // ==================== UDP通信配置组 ====================
    ConfigGroup udpGroup("UDPCommunication", "UDP通信配置");
    udpGroup.keys << QLinkAppConfig::ConfigKeys::UDP_LOCAL_PORT
                  << QLinkAppConfig::ConfigKeys::UDP_REMOTE_ADDRESS
                  << QLinkAppConfig::ConfigKeys::UDP_REMOTE_PORT;
    addConfigGroup(udpGroup);
    
    // ==================== 通用通信配置组 ====================
    ConfigGroup commCommonGroup("CommunicationCommon", "通用通信配置");
    commCommonGroup.keys << QLinkAppConfig::ConfigKeys::COMM_RETRY_COUNT
                         << QLinkAppConfig::ConfigKeys::COMM_RETRY_INTERVAL
                         << QLinkAppConfig::ConfigKeys::COMM_AUTO_RECONNECT;
    addConfigGroup(commCommonGroup);
}

void QLinkConfigManager::initializeDefaultTemplates()
{
    // 默认配置模板
    ConfigTemplate defaultTemplate("default", "默认配置");
    defaultTemplate.values = m_config->getDefaults();
    addConfigTemplate(defaultTemplate);
    
    // 开发环境模板
    ConfigTemplate devTemplate("development", "开发环境配置");
    devTemplate.values = m_config->getDefaults();
    devTemplate.values[QLinkAppConfig::ConfigKeys::LOG_LEVEL] = "DEBUG";
    devTemplate.values[QLinkAppConfig::ConfigKeys::DATA_SAMPLING_RATE] = 100;
    addConfigTemplate(devTemplate);
    
    // 生产环境模板
    ConfigTemplate prodTemplate("production", "生产环境配置");
    prodTemplate.values = m_config->getDefaults();
    prodTemplate.values[QLinkAppConfig::ConfigKeys::LOG_LEVEL] = "WARNING";
    prodTemplate.values[QLinkAppConfig::ConfigKeys::DATA_SAMPLING_RATE] = 1000;
    addConfigTemplate(prodTemplate);
}

QString QLinkConfigManager::generateBackupFileName() const
{
    QString backupDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/backups";
    QDir dir;
    dir.mkpath(backupDir);
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return backupDir + "/config_backup_" + timestamp + ".json";
}

bool QLinkConfigManager::isValidGroupName(const QString& groupName) const
{
    return !groupName.isEmpty() && groupName.length() <= 50;
}

bool QLinkConfigManager::isValidTemplateName(const QString& templateName) const
{
    return !templateName.isEmpty() && templateName.length() <= 50;
}
