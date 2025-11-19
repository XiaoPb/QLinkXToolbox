#ifndef YAMLCONFIG_H
#define YAMLCONFIG_H

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <QStringList>
#include <QMutex>
#include <QScopedPointer>
#include "QLinkShared.h"
#include <yaml-cpp/yaml.h>


class YamlConfigPrivate;

class QLINKXTOOLBOX_SHARED_EXPORT YamlConfig
{
public:
    // 枚举类型，兼容QSettings
    enum Format {
        NativeFormat = 0,
        IniFormat,
        InvalidFormat = 16
    };
    
    enum Scope {
        UserScope = 0,
        SystemScope
    };
    
    enum Status {
        NoError = 0,
        AccessError,
        FormatError
    };

    // 构造函数
    explicit YamlConfig(const QString& organization, const QString& application = QString(), QObject* parent = nullptr);
    explicit YamlConfig(QObject* parent = nullptr);
    explicit YamlConfig(Scope scope, const QString& organization, const QString& application = QString(), QObject* parent = nullptr);
    explicit YamlConfig(Format format, Scope scope, const QString& organization, const QString& application = QString(), QObject* parent = nullptr);
    explicit YamlConfig(const QString& fileName, Format format = NativeFormat, QObject* parent = nullptr);
    
    ~YamlConfig();

    // 禁用拷贝和赋值
    YamlConfig(const YamlConfig&) = delete;
    YamlConfig& operator=(const YamlConfig&) = delete;

    // 基本操作接口
    void setValue(const QString& key, const QVariant& value);
    QVariant value(const QString& key, const QVariant& defaultValue = QVariant()) const;
    
    void remove(const QString& key);
    bool contains(const QString& key) const;
    QStringList allKeys() const;
    QStringList childKeys() const;
    QStringList childGroups() const;
    
    void beginGroup(const QString& prefix);
    void endGroup();
    QString group() const;
    
    void sync();
    void clear();
    
    // 状态信息
    Status status() const;
    bool isWritable() const;
    
    // 文件信息
    QString fileName() const;
    QString organizationName() const;
    QString applicationName() const;
    
    // 设置自动保存
    void setAutoSave(bool autoSave);
    bool autoSave() const;

    // 调试方法
    QString toString() const;
    void debugPrint() const;

private:
    QScopedPointer<YamlConfigPrivate> d_ptr;
    Q_DECLARE_PRIVATE(YamlConfig)
};

#endif // YAMLCONFIG_H
