
#include "YamlConfig.h"
#include <yaml-cpp/yaml.h>
#include <QDir>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include <QMutexLocker>

class YamlConfigPrivate
{
public:
    YamlConfigPrivate() = default;

    void initConfigFile();
    bool loadConfig();
    bool saveConfig();
    bool verifyFileContent(const QString& filePath);

    QVariant getValue(const QString& key) const;
    void setValue(const QString& key, const QVariant& value);
    void remove(const QString& key);
    bool contains(const QString& key) const;

    QStringList allKeys() const;
    QStringList childKeys() const;
    QStringList childGroups() const;

    // YAML与QVariant转换
    QVariant yamlNodeToVariant(const YAML::Node& node) const;
    YAML::Node variantToYamlNode(const QVariant& variant) const;

    // 辅助函数
    QVariant getNestedValue(const QVariantMap& map, const QStringList& keys) const;
    void setNestedValue(QVariantMap& map, const QStringList& keys, const QVariant& value);
    void removeNestedValue(QVariantMap& map, const QStringList& keys);
    bool containsNestedValue(const QVariantMap& map, const QStringList& keys) const;

    void setNestedValueRecursive(QVariantMap& map, const QStringList& keys, const QVariant& value, int depth = 0);
    bool containsNestedValueRecursive(const QVariantMap& map, const QStringList& keys, int depth = 0) const;
    QVariant getNestedValueRecursive(const QVariantMap& map, const QStringList& keys, int depth = 0) const;
    void removeNestedValueRecursive(QVariantMap& map, const QStringList& keys, int depth = 0);


    QStringList getAllKeysFromMap(const QVariantMap& map, const QString& prefix = "") const;
    QStringList getChildKeysFromMap(const QVariantMap& map) const;
    QStringList getChildGroupsFromMap(const QVariantMap& map) const;

    // 成员变量
    YamlConfig::Format format = YamlConfig::NativeFormat;
    YamlConfig::Scope scope = YamlConfig::UserScope;
    QString organization;
    QString application;
    QString fileName;
    QString currentGroup;

    QVariantMap dataMap;  // 主要使用这个来管理数据
    mutable QMutex mutex;

    YamlConfig::Status status = YamlConfig::NoError;
    bool isWritable = true;
    bool autoSave = true;
    bool modified = false;
};


// YamlConfig 实现
YamlConfig::YamlConfig(const QString& organization, const QString& application, QObject* parent)
    : d_ptr(new YamlConfigPrivate())
{
    Q_UNUSED(parent)
    Q_D(YamlConfig);
    d->organization = organization;
    d->application = application;
    d->initConfigFile();
    d->loadConfig();
}

YamlConfig::YamlConfig(QObject* parent)
    : d_ptr(new YamlConfigPrivate())
{
    Q_UNUSED(parent)
    Q_D(YamlConfig);
    d->organization = "DefaultOrganization";
    d->application = "DefaultApplication";
    d->initConfigFile();
    d->loadConfig();
}

YamlConfig::YamlConfig(Scope scope, const QString& organization, const QString& application, QObject* parent)
    : d_ptr(new YamlConfigPrivate())
{
    Q_UNUSED(parent)
    Q_D(YamlConfig);
    d->scope = scope;
    d->organization = organization;
    d->application = application;
    d->initConfigFile();
    d->loadConfig();
}

YamlConfig::YamlConfig(Format format, Scope scope, const QString& organization, const QString& application, QObject* parent)
    : d_ptr(new YamlConfigPrivate())
{
    Q_UNUSED(parent)
    Q_D(YamlConfig);
    d->format = format;
    d->scope = scope;
    d->organization = organization;
    d->application = application;
    d->initConfigFile();
    d->loadConfig();
}

YamlConfig::YamlConfig(const QString& fileName, Format format, QObject* parent)
    : d_ptr(new YamlConfigPrivate())
{
    Q_UNUSED(parent)
    Q_D(YamlConfig);
    d->fileName = fileName;
    d->format = format;
    d->loadConfig();
}

YamlConfig::~YamlConfig()
{
    sync();
}

void YamlConfig::setValue(const QString& key, const QVariant& value)
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    d->setValue(key, value);
    d->modified = true;
    
    if (d->autoSave) {
        locker.unlock();
        sync();
    }
}

QVariant YamlConfig::value(const QString& key, const QVariant& defaultValue) const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    if (d->getValue(key).isNull()) {
        return defaultValue;
    }
    return d->getValue(key);
}

void YamlConfig::remove(const QString& key)
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    d->remove(key);
    d->modified = true;
    
    if (d->autoSave) {
        locker.unlock();
        sync();
    }
}

bool YamlConfig::contains(const QString& key) const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    return d->contains(key);
}

QStringList YamlConfig::allKeys() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    return d->allKeys();
}

QStringList YamlConfig::childKeys() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    return d->childKeys();
}

QStringList YamlConfig::childGroups() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    return d->childGroups();
}

void YamlConfig::beginGroup(const QString& prefix)
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    if (d->currentGroup.isEmpty()) {
        d->currentGroup = prefix;
    } else {
        d->currentGroup += "/" + prefix;
    }
}

void YamlConfig::endGroup()
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    int lastSlash = d->currentGroup.lastIndexOf('/');
    if (lastSlash == -1) {
        d->currentGroup.clear();
    } else {
        d->currentGroup = d->currentGroup.left(lastSlash);
    }
}

QString YamlConfig::group() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    return d->currentGroup;
}

void YamlConfig::sync()
{
    Q_D(YamlConfig);
    if (d->modified) {
        d->saveConfig();
    }
}

void YamlConfig::clear()
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    d->dataMap.clear();
    d->modified = true;
    
    if (d->autoSave) {
        locker.unlock();
        sync();
    }
}

YamlConfig::Status YamlConfig::status() const
{
    Q_D(const YamlConfig);
    return d->status;
}

bool YamlConfig::isWritable() const
{
    Q_D(const YamlConfig);
    return d->isWritable;
}

QString YamlConfig::fileName() const
{
    Q_D(const YamlConfig);
    return d->fileName;
}

QString YamlConfig::organizationName() const
{
    Q_D(const YamlConfig);
    return d->organization;
}

QString YamlConfig::applicationName() const
{
    Q_D(const YamlConfig);
    return d->application;
}

void YamlConfig::setAutoSave(bool autoSave)
{
    Q_D(YamlConfig);
    QMutexLocker locker(&d->mutex);
    d->autoSave = autoSave;
}

bool YamlConfig::autoSave() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    return d->autoSave;
}

QString YamlConfig::toString() const
{
    Q_D(const YamlConfig);
    QMutexLocker locker(&d->mutex);
    
    QString result;
    QTextStream stream(&result);
    stream << "YamlConfig:\n";
    stream << "  File: " << d->fileName << "\n";
    stream << "  Organization: " << d->organization << "\n";
    stream << "  Application: " << d->application << "\n";
    stream << "  Current Group: " << d->currentGroup << "\n";
    stream << "  Data: " << d->dataMap.size() << " entries\n";
    
    return result;
}

void YamlConfig::debugPrint() const
{
    qDebug() << toString();
}

// YamlConfigPrivate 实现
void YamlConfigPrivate::initConfigFile()
{
    if (fileName.isEmpty()) {
        QString configDir;
        
        if (scope == YamlConfig::UserScope) {
            // 用户作用域，通常在家目录下
            configDir = QDir::homePath() + "/.config";
            if (!organization.isEmpty()) {
                configDir += "/" + organization;
            }
        } else {
            // 系统作用域，通常在/etc下
            configDir = "/etc";
            if (!organization.isEmpty()) {
                configDir += "/" + organization;
            }
        }
        
        // 确保目录存在
        QDir dir(configDir);
        if (!dir.exists()) {
            dir.mkpath(".");
        }
        
        if (application.isEmpty()) {
            fileName = configDir + "/config.yaml";
        } else {
            fileName = configDir + "/" + application + ".yaml";
        }
    }
}

bool YamlConfigPrivate::loadConfig()
{
    QMutexLocker locker(&mutex);
    
    QFile file(fileName);
    if (!file.exists()) {
        dataMap.clear();
        status = YamlConfig::NoError;
        return true;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        status = YamlConfig::AccessError;
        isWritable = false;
        qWarning() << "Cannot open config file for reading:" << fileName;
        dataMap.clear();
        return false;
    }
    
    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);
    QString content = in.readAll();
    file.close();
    
    try {
        YAML::Node rootNode = YAML::Load(content.toStdString());
        dataMap = yamlNodeToVariant(rootNode).toMap();
        status = YamlConfig::NoError;
        modified = false;
        return true;
    } catch (const YAML::Exception& e) {
        status = YamlConfig::FormatError;
        qWarning() << "Error parsing YAML config file:" << e.what();
        dataMap.clear();
        return false;
    }
}
bool YamlConfigPrivate::saveConfig()
{
    QMutexLocker locker(&mutex);

    if (!modified) {
        return true;
    }

    // 确保目录存在
    QFileInfo fileInfo(fileName);
    QDir dir = fileInfo.absoluteDir();
    if (!dir.exists()) {
        if (!dir.mkpath(".")) {
            status = YamlConfig::AccessError;
            qWarning() << "Cannot create config directory:" << dir.absolutePath();
            return false;
        }
    }

    // 使用临时文件模式（更安全）
    QString tempFileName = fileName + ".tmp";

    // 删除可能存在的临时文件
    if (QFile::exists(tempFileName)) {
        QFile::remove(tempFileName);
    }

    QFile tempFile(tempFileName);
    if (!tempFile.open(QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {
        status = YamlConfig::AccessError;
        qWarning() << "Cannot open temp file for writing:" << tempFileName;
        return false;
    }

    try {
        YAML::Node rootNode = variantToYamlNode(dataMap);
        YAML::Emitter emitter;
        emitter << rootNode;

        QTextStream out(&tempFile);
        out.setEncoding(QStringConverter::Utf8);
        out << QString::fromStdString(emitter.c_str());
        tempFile.close();

        // 验证临时文件内容
        if (!verifyFileContent(tempFileName)) {
            throw YAML::Exception(YAML::Mark::null_mark(), "Temp file verification failed");
        }

        // 备份原文件（如果存在）
        QString backupFileName = fileName + ".bak";
        bool hasOriginalFile = QFile::exists(fileName);

        if (hasOriginalFile) {
            // 尝试备份，但不强求成功
            QFile::remove(backupFileName); // 忽略失败
            QFile::copy(fileName, backupFileName); // 忽略失败
        }

        // 替换原文件
        if (hasOriginalFile) {
            QFile::remove(fileName);
        }

        if (!QFile::rename(tempFileName, fileName)) {
            throw YAML::Exception(YAML::Mark::null_mark(), "Failed to rename temp file");
        }

        // 清理备份文件（如果存在）
        if (QFile::exists(backupFileName)) {
            QFile::remove(backupFileName); // 忽略失败
        }

        status = YamlConfig::NoError;
        modified = false;
        return true;

    } catch (const std::exception& e) {
        status = YamlConfig::FormatError;
        qWarning() << "Error saving config:" << e.what();

        // 清理临时文件
        tempFile.close();
        QFile::remove(tempFileName);

        return false;
    }
}

bool YamlConfigPrivate::verifyFileContent(const QString& filePath)
{
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    QTextStream in(&file);
    QString content = in.readAll();
    file.close();

    // 简单验证：文件不为空
    return !content.trimmed().isEmpty();
}

QVariant YamlConfigPrivate::getValue(const QString& key) const
{
    QString fullKey = currentGroup.isEmpty() ? key : currentGroup + "/" + key;
    QStringList keyParts = fullKey.split('/', Qt::SkipEmptyParts);
    
    if (keyParts.isEmpty()) {
        return QVariant();
    }
    
    return getNestedValue(dataMap, keyParts);
}

void YamlConfigPrivate::setValue(const QString& key, const QVariant& value)
{
    QString fullKey = currentGroup.isEmpty() ? key : currentGroup + "/" + key;
    QStringList keyParts = fullKey.split('/', Qt::SkipEmptyParts);
    
    if (keyParts.isEmpty()) {
        return;
    }
    
    setNestedValue(dataMap, keyParts, value);
}

void YamlConfigPrivate::remove(const QString& key)
{
    QString fullKey = currentGroup.isEmpty() ? key : currentGroup + "/" + key;
    QStringList keyParts = fullKey.split('/', Qt::SkipEmptyParts);
    
    if (keyParts.isEmpty()) {
        return;
    }
    
    removeNestedValue(dataMap, keyParts);
}

bool YamlConfigPrivate::contains(const QString& key) const
{
    QString fullKey = currentGroup.isEmpty() ? key : currentGroup + "/" + key;
    QStringList keyParts = fullKey.split('/', Qt::SkipEmptyParts);
    
    if (keyParts.isEmpty()) {
        return false;
    }
    
    return containsNestedValue(dataMap, keyParts);
}

QStringList YamlConfigPrivate::allKeys() const
{
    QVariantMap targetMap = dataMap;
    
    if (!currentGroup.isEmpty()) {
        QStringList groupParts = currentGroup.split('/', Qt::SkipEmptyParts);
        targetMap = getNestedValue(dataMap, groupParts).toMap();
    }
    
    return getAllKeysFromMap(targetMap);
}

QStringList YamlConfigPrivate::childKeys() const
{
    QVariantMap targetMap = dataMap;
    
    if (!currentGroup.isEmpty()) {
        QStringList groupParts = currentGroup.split('/', Qt::SkipEmptyParts);
        targetMap = getNestedValue(dataMap, groupParts).toMap();
    }
    
    return getChildKeysFromMap(targetMap);
}

QStringList YamlConfigPrivate::childGroups() const
{
    QVariantMap targetMap = dataMap;
    
    if (!currentGroup.isEmpty()) {
        QStringList groupParts = currentGroup.split('/', Qt::SkipEmptyParts);
        targetMap = getNestedValue(dataMap, groupParts).toMap();
    }
    
    return getChildGroupsFromMap(targetMap);
}

// YAML与QVariant转换实现
QVariant YamlConfigPrivate::yamlNodeToVariant(const YAML::Node& node) const
{
    if (node.IsScalar()) {
        std::string value = node.as<std::string>();
        
        // 尝试转换为数值类型
        try {
            if (node.Tag() == "!!int") {
                return QVariant(node.as<int>());
            } else if (node.Tag() == "!!float") {
                return QVariant(node.as<double>());
            } else if (node.Tag() == "!!bool") {
                return QVariant(node.as<bool>());
            }
        } catch (...) {
            // 转换失败，保持字符串
        }
        
        // 检查是否是布尔值的字符串表示
        QString strValue = QString::fromStdString(value);
        if (strValue.compare("true", Qt::CaseInsensitive) == 0) {
            return QVariant(true);
        } else if (strValue.compare("false", Qt::CaseInsensitive) == 0) {
            return QVariant(false);
        }
        
        return QVariant(strValue);
    } else if (node.IsSequence()) {
        QVariantList list;
        for (size_t i = 0; i < node.size(); ++i) {
            list.append(yamlNodeToVariant(node[i]));
        }
        return list;
    } else if (node.IsMap()) {
        QVariantMap map;
        for (YAML::const_iterator it = node.begin(); it != node.end(); ++it) {
            QString key = QString::fromStdString(it->first.as<std::string>());
            map[key] = yamlNodeToVariant(it->second);
        }
        return map;
    }
    
    return QVariant();
}

YAML::Node YamlConfigPrivate::variantToYamlNode(const QVariant& variant) const
{
    switch (variant.typeId()) {
    case QMetaType::Int:
        return YAML::Node(variant.toInt());
    case QMetaType::UInt:
        return YAML::Node(variant.toUInt());
    case QMetaType::LongLong:
        return YAML::Node(variant.toLongLong());
    case QMetaType::ULongLong:
        return YAML::Node(variant.toULongLong());
    case QMetaType::Double:
        return YAML::Node(variant.toDouble());
    case QMetaType::Bool:
        return YAML::Node(variant.toBool());
    case QMetaType::QString:
        return YAML::Node(variant.toString().toStdString());
    case QMetaType::QStringList: {
        YAML::Node sequence(YAML::NodeType::Sequence);
        QStringList list = variant.toStringList();
        for (const QString& item : list) {
            sequence.push_back(item.toStdString());
        }
        return sequence;
    }
    case QMetaType::QVariantList: {
        YAML::Node sequence(YAML::NodeType::Sequence);
        QVariantList list = variant.toList();
        for (const QVariant& item : list) {
            sequence.push_back(variantToYamlNode(item));
        }
        return sequence;
    }
    case QMetaType::QVariantMap: {
        YAML::Node map(YAML::NodeType::Map);
        QVariantMap qmap = variant.toMap();
        for (auto it = qmap.begin(); it != qmap.end(); ++it) {
            map[it.key().toStdString()] = variantToYamlNode(it.value());
        }
        return map;
    }
    default:
        return YAML::Node(variant.toString().toStdString());
    }
}

// 辅助函数实现
QVariant YamlConfigPrivate::getNestedValue(const QVariantMap& map, const QStringList& keys) const
{
    if (keys.isEmpty()) {
        return QVariant();
    }
    return getNestedValueRecursive(map, keys);
}

void YamlConfigPrivate::setNestedValue(QVariantMap& map, const QStringList& keys, const QVariant& value)
{
    if (keys.isEmpty()) {
        return;
    }
    setNestedValueRecursive(map, keys, value);
}

void YamlConfigPrivate::removeNestedValue(QVariantMap& map, const QStringList& keys)
{
    if (keys.isEmpty()) {
        return;
    }
    removeNestedValueRecursive(map, keys);
}

bool YamlConfigPrivate::containsNestedValue(const QVariantMap& map, const QStringList& keys) const
{
    if (keys.isEmpty()) {
        return false;
    }
    return containsNestedValueRecursive(map, keys);
}

// 在 YamlConfigPrivate 类中添加递归实现
void YamlConfigPrivate::setNestedValueRecursive(QVariantMap& map, const QStringList& keys, const QVariant& value, int depth)
{
    if (depth == keys.size() - 1) {
        // 到达最后一个键，设置值
        map[keys[depth]] = value;
        return;
    }

    const QString& currentKey = keys[depth];
    if (!map.contains(currentKey) || !map[currentKey].canConvert<QVariantMap>()) {
        map[currentKey] = QVariantMap();
    }

    QVariantMap nestedMap = map[currentKey].toMap();
    setNestedValueRecursive(nestedMap, keys, value, depth + 1);
    map[currentKey] = nestedMap;
}

bool YamlConfigPrivate::containsNestedValueRecursive(const QVariantMap& map, const QStringList& keys, int depth) const
{
    if (depth >= keys.size()) {
        return true;
    }

    const QString& currentKey = keys[depth];
    if (!map.contains(currentKey)) {
        return false;
    }

    if (depth == keys.size() - 1) {
        return true;
    }

    if (!map[currentKey].canConvert<QVariantMap>()) {
        return false;
    }

    QVariantMap nestedMap = map[currentKey].toMap();
    return containsNestedValueRecursive(nestedMap, keys, depth + 1);
}

QVariant YamlConfigPrivate::getNestedValueRecursive(const QVariantMap& map, const QStringList& keys, int depth) const
{
    if (depth >= keys.size()) {
        return QVariant();
    }

    const QString& currentKey = keys[depth];
    if (!map.contains(currentKey)) {
        return QVariant();
    }

    if (depth == keys.size() - 1) {
        return map[currentKey];
    }

    if (!map[currentKey].canConvert<QVariantMap>()) {
        return QVariant();
    }

    QVariantMap nestedMap = map[currentKey].toMap();
    return getNestedValueRecursive(nestedMap, keys, depth + 1);
}

void YamlConfigPrivate::removeNestedValueRecursive(QVariantMap& map, const QStringList& keys, int depth)
{
    if (depth >= keys.size()) {
        return;
    }

    const QString& currentKey = keys[depth];
    if (!map.contains(currentKey)) {
        return;
    }

    if (depth == keys.size() - 1) {
        map.remove(currentKey);
        return;
    }

    if (!map[currentKey].canConvert<QVariantMap>()) {
        return;
    }

    QVariantMap nestedMap = map[currentKey].toMap();
    removeNestedValueRecursive(nestedMap, keys, depth + 1);

    // 如果子map为空，移除当前键
    if (nestedMap.isEmpty()) {
        map.remove(currentKey);
    } else {
        map[currentKey] = nestedMap;
    }
}

QStringList YamlConfigPrivate::getAllKeysFromMap(const QVariantMap& map, const QString& prefix) const
{
    QStringList keys;
    
    for (auto it = map.begin(); it != map.end(); ++it) {
        QString fullKey = prefix.isEmpty() ? it.key() : prefix + "/" + it.key();
        
        if (it.value().canConvert<QVariantMap>()) {
            keys.append(getAllKeysFromMap(it.value().toMap(), fullKey));
        } else {
            keys.append(fullKey);
        }
    }
    
    return keys;
}

QStringList YamlConfigPrivate::getChildKeysFromMap(const QVariantMap& map) const
{
    QStringList keys;
    
    for (auto it = map.begin(); it != map.end(); ++it) {
        if (!it.value().canConvert<QVariantMap>()) {
            keys.append(it.key());
        }
    }
    
    return keys;
}

QStringList YamlConfigPrivate::getChildGroupsFromMap(const QVariantMap& map) const
{
    QStringList groups;
    
    for (auto it = map.begin(); it != map.end(); ++it) {
        if (it.value().canConvert<QVariantMap>()) {
            groups.append(it.key());
        }
    }
    
    return groups;
}
