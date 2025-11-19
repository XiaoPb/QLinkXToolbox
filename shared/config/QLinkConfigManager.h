#pragma once

#ifndef QLINKCONFIGMANAGER_H
#define QLINKCONFIGMANAGER_H

#include <QObject>
#include <QMap>
#include <QVariant>
#include <QString>
#include "QLinkShared.h"
#include "QLinkAppConfig.h"

/**
 * @brief 高级配置管理器类
 * 
 * 提供配置分组、配置模板、配置版本管理等功能
 */
class QLINKXTOOLBOX_SHARED_EXPORT QLinkConfigManager : public QObject
{
    Q_OBJECT

public:
    /**
     * @brief 配置组结构体
     * 
     * 用于按功能模块对配置项进行分组管理
     */
    struct ConfigGroup {
        QString name;           //!< 组名称
        QString description;    //!< 组描述
        QStringList keys;       //!< 组内配置键列表
        
        /**
         * @brief 构造函数
         * @param groupName 组名称
         * @param groupDesc 组描述
         */
        ConfigGroup(const QString& groupName = "", const QString& groupDesc = "")
            : name(groupName), description(groupDesc) {}
    };
    
    /**
     * @brief 配置模板结构体
     * 
     * 用于预定义配置模板，便于快速应用常用配置
     */
    struct ConfigTemplate {
        QString name;           //!< 模板名称
        QString description;    //!< 模板描述
        QVariantMap values;     //!< 模板值
        
        /**
         * @brief 构造函数
         * @param templateName 模板名称
         * @param templateDesc 模板描述
         */
        ConfigTemplate(const QString& templateName = "", const QString& templateDesc = "")
            : name(templateName), description(templateDesc) {}
    };

    explicit QLinkConfigManager(QObject* parent = nullptr);
    explicit QLinkConfigManager(const QString& configFile, QObject* parent);
    explicit QLinkConfigManager(QLinkAppConfig* config, QObject* parent = nullptr);
    virtual ~QLinkConfigManager();

    // 配置组管理
    void addConfigGroup(const ConfigGroup& group);
    void removeConfigGroup(const QString& groupName);
    QList<ConfigGroup> getConfigGroups() const;
    ConfigGroup getConfigGroup(const QString& groupName) const;
    
    // 配置模板管理
    void addConfigTemplate(const ConfigTemplate& configTemplate);
    void removeConfigTemplate(const QString& templateName);
    void applyTemplate(const QString& templateName);
    QList<ConfigTemplate> getConfigTemplates() const;
    
    // 批量操作
    void setGroupValues(const QString& groupName, const QVariantMap& values);
    QVariantMap getGroupValues(const QString& groupName) const;
    
    // 配置验证和修复
    bool validateGroup(const QString& groupName) const;
    void repairGroup(const QString& groupName);
    
    // 配置备份和恢复
    bool backupConfig(const QString& backupPath = QString());
    bool restoreConfig(const QString& backupPath);
    QList<QString> getAvailableBackups() const;
    
    // 配置版本管理
    void setConfigVersion(const QString& version);
    QString getConfigVersion() const;
    bool isConfigCompatible(const QString& requiredVersion) const;
    
    // 配置迁移
    bool migrateConfig(const QString& fromVersion, const QString& toVersion);
    
    // 统计信息
    int getConfigCount() const;
    int getGroupCount() const;
    int getTemplateCount() const;
    
    // 获取底层配置对象
    QLinkAppConfig* getConfig() const;
    void setConfig(QLinkAppConfig* config);

public slots:
    /**
     * @brief 保存所有配置
     */
    void saveAll();
    
    /**
     * @brief 重新加载配置
     */
    void reloadAll();
    
    /**
     * @brief 重置所有配置为默认值
     */
    void resetAll();
    
    /**
     * @brief 导出配置到文件
     */
    bool exportConfig(const QString& filename);
    
    /**
     * @brief 从文件导入配置
     */
    bool importConfig(const QString& filename);

signals:
    /**
     * @brief 配置组已添加信号
     */
    void configGroupAdded(const QString& groupName);
    
    /**
     * @brief 配置组已移除信号
     */
    void configGroupRemoved(const QString& groupName);
    
    /**
     * @brief 配置模板已应用信号
     */
    void configTemplateApplied(const QString& templateName);
    
    /**
     * @brief 配置已备份信号
     */
    void configBackupCreated(const QString& backupPath);
    
    /**
     * @brief 配置已恢复信号
     */
    void configRestored(const QString& backupPath);
    
    /**
     * @brief 配置已迁移信号
     */
    void configMigrated(const QString& fromVersion, const QString& toVersion);

private:
    void initializeDefaultGroups();
    void initializeDefaultTemplates();
    QString generateBackupFileName() const;
    bool isValidGroupName(const QString& groupName) const;
    bool isValidTemplateName(const QString& templateName) const;
    
private:
    QLinkAppConfig* m_config;                          // 底层配置对象
    QMap<QString, ConfigGroup> m_configGroups;        // 配置组映射
    QMap<QString, ConfigTemplate> m_configTemplates;    // 配置模板映射
    QString m_configVersion;                           // 配置版本
    
    // 禁用拷贝和赋值
    QLinkConfigManager(const QLinkConfigManager&) = delete;
    QLinkConfigManager& operator=(const QLinkConfigManager&) = delete;
};

#endif // QLINKCONFIGMANAGER_H
