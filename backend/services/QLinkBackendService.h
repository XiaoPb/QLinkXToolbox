#pragma once

#ifndef QLINKBACKENDSERVICE_H
#define QLINKBACKENDSERVICE_H

#include <QObject>
#include <QSharedPointer>
#include "../communication/QLinkCommunicationManager.h"
#include "../data/QLinkDataService.h"
#include "../core/utils/QLinkConfigManager.h"
#include "../core/utils/QLinkLogger.h"

class QLinkBackendService : public QObject
{
    Q_OBJECT

public:
    explicit QLinkBackendService(QObject* parent = nullptr);
    virtual ~QLinkBackendService();

    // 服务初始化
    bool initialize();
    void shutdown();
    bool isInitialized() const;

    // 通信管理
    QSharedPointer<QLinkCommunicationManager> getCommunicationManager() const;
    
    // 数据服务
    QSharedPointer<QLinkDataService> getDataService() const;
    
    // 配置管理
    QSharedPointer<QLinkConfigManager> getConfigManager() const;
    
    // 日志管理
    QSharedPointer<QLinkLogger> getLogger() const;

    // 应用状态
    QString getApplicationVersion() const;
    QString getApplicationName() const;
    bool isRunning() const;

public slots:
    // 应用控制
    void startApplication();
    void stopApplication();
    void restartApplication();
    
    // 配置管理
    void loadConfiguration(const QString& configPath);
    void saveConfiguration(const QString& configPath);
    
    // 日志管理
    void setLogLevel(QLinkLogger::LogLevel level);
    void enableFileLogging(const QString& logPath);
    void disableFileLogging();

signals:
    // 应用状态信号
    void applicationStarted();
    void applicationStopped();
    void applicationError(const QString& error);
    
    // 服务状态信号
    void serviceInitialized();
    void serviceShutdown();
    
    // 配置信号
    void configurationLoaded();
    void configurationSaved();
    void configurationError(const QString& error);

private:
    void initializeServices();
    void cleanupServices();
    void setupConnections();

private:
    QSharedPointer<QLinkCommunicationManager> m_communicationManager;
    QSharedPointer<QLinkDataService> m_dataService;
    QSharedPointer<QLinkConfigManager> m_configManager;
    QSharedPointer<QLinkLogger> m_logger;
    
    bool m_initialized;
    bool m_running;
};

#endif // QLINKBACKENDSERVICE_H