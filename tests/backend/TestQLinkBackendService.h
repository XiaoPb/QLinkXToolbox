#pragma once

#ifndef TESTQLINKBACKENDSERVICE_H
#define TESTQLINKBACKENDSERVICE_H

#include <QObject>
#include <QTest>
#include "../../backend/services/QLinkBackendService.h"

class TestQLinkBackendService : public QObject
{
    Q_OBJECT

private slots:
    // 初始化测试
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    // 服务管理测试
    void testServiceInitialization();
    void testServiceShutdown();
    void testServiceReinitialization();
    
    // 应用控制测试
    void testApplicationStartStop();
    void testApplicationRestart();
    
    // 配置管理测试
    void testConfigurationLoading();
    void testConfigurationSaving();
    
    // 通信管理测试
    void testCommunicationManagerAccess();
    void testCommunicationManagerSignals();
    
    // 数据服务测试
    void testDataServiceAccess();
    void testDataServiceIntegration();
    
    // 日志管理测试
    void testLogLevelSetting();
    void testFileLogging();
    
    // 错误处理测试
    void testErrorHandling();
    void testServiceRecovery();

private:
    QLinkBackendService* m_backendService;
    QString m_testConfigPath;
    QString m_testLogPath;
};

#endif // TESTQLINKBACKENDSERVICE_H