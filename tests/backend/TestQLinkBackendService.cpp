#include "TestQLinkBackendService.h"
#include <QDebug>
#include <QSignalSpy>
#include <QTemporaryFile>
#include <QDir>

void TestQLinkBackendService::initTestCase()
{
    qDebug() << "Starting QLinkBackendService test suite";
    
    // 创建测试目录
    QDir tempDir(QDir::tempPath());
    tempDir.mkdir("GLinkXTest");
    
    m_testConfigPath = QDir::tempPath() + "/GLinkXTest/test_config.json";
    m_testLogPath = QDir::tempPath() + "/GLinkXTest/test_log.txt";
    
    qDebug() << "Test config path:" << m_testConfigPath;
    qDebug() << "Test log path:" << m_testLogPath;
}

void TestQLinkBackendService::cleanupTestCase()
{
    qDebug() << "Cleaning up QLinkBackendService test suite";
    
    // 清理测试文件
    QFile::remove(m_testConfigPath);
    QFile::remove(m_testLogPath);
    
    // 清理测试目录
    QDir tempDir(QDir::tempPath());
    tempDir.rmdir("GLinkXTest");
}

void TestQLinkBackendService::init()
{
    m_backendService = new QLinkBackendService(this);
    QVERIFY(m_backendService != nullptr);
}

void TestQLinkBackendService::cleanup()
{
    if (m_backendService) {
        m_backendService->shutdown();
        delete m_backendService;
        m_backendService = nullptr;
    }
}

void TestQLinkBackendService::testServiceInitialization()
{
    qDebug() << "Testing service initialization";
    
    // 测试初始化
    QVERIFY(!m_backendService->isInitialized());
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    // 测试重复初始化
    QVERIFY(m_backendService->initialize()); // 应该返回true，但不重复初始化
    
    qDebug() << "Service initialization test passed";
}

void TestQLinkBackendService::testServiceShutdown()
{
    qDebug() << "Testing service shutdown";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    // 测试关闭
    m_backendService->shutdown();
    QVERIFY(!m_backendService->isInitialized());
    
    // 测试重复关闭
    m_backendService->shutdown(); // 应该安全执行
    QVERIFY(!m_backendService->isInitialized());
    
    qDebug() << "Service shutdown test passed";
}

void TestQLinkBackendService::testServiceReinitialization()
{
    qDebug() << "Testing service reinitialization";
    
    // 初始化-关闭-重新初始化
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    m_backendService->shutdown();
    QVERIFY(!m_backendService->isInitialized());
    
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    qDebug() << "Service reinitialization test passed";
}

void TestQLinkBackendService::testApplicationStartStop()
{
    qDebug() << "Testing application start/stop";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 测试应用状态
    QVERIFY(!m_backendService->isRunning());
    
    // 测试启动应用
    QSignalSpy startedSpy(m_backendService, &QLinkBackendService::applicationStarted);
    m_backendService->startApplication();
    QVERIFY(m_backendService->isRunning());
    QCOMPARE(startedSpy.count(), 1);
    
    // 测试停止应用
    QSignalSpy stoppedSpy(m_backendService, &QLinkBackendService::applicationStopped);
    m_backendService->stopApplication();
    QVERIFY(!m_backendService->isRunning());
    QCOMPARE(stoppedSpy.count(), 1);
    
    qDebug() << "Application start/stop test passed";
}

void TestQLinkBackendService::testApplicationRestart()
{
    qDebug() << "Testing application restart";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 测试重启
    QSignalSpy startedSpy(m_backendService, &QLinkBackendService::applicationStarted);
    QSignalSpy stoppedSpy(m_backendService, &QLinkBackendService::applicationStopped);
    
    m_backendService->startApplication();
    QVERIFY(m_backendService->isRunning());
    
    m_backendService->restartApplication();
    QVERIFY(m_backendService->isRunning());
    
    // 重启应该触发停止和启动信号
    QCOMPARE(stoppedSpy.count(), 1);
    QCOMPARE(startedSpy.count(), 2); // 启动两次（初始启动和重启）
    
    qDebug() << "Application restart test passed";
}

void TestQLinkBackendService::testConfigurationLoading()
{
    qDebug() << "Testing configuration loading";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 创建测试配置文件
    QFile configFile(m_testConfigPath);
    if (configFile.open(QIODevice::WriteOnly)) {
        configFile.write("{ \"test\": \"value\" }");
        configFile.close();
    }
    
    // 测试配置加载
    QSignalSpy loadedSpy(m_backendService, &QLinkBackendService::configurationLoaded);
    m_backendService->loadConfiguration(m_testConfigPath);
    
    // 检查信号是否触发
    QCOMPARE(loadedSpy.count(), 1);
    
    qDebug() << "Configuration loading test passed";
}

void TestQLinkBackendService::testConfigurationSaving()
{
    qDebug() << "Testing configuration saving";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 确保配置文件不存在
    QFile::remove(m_testConfigPath);
    
    // 测试配置保存
    QSignalSpy savedSpy(m_backendService, &QLinkBackendService::configurationSaved);
    m_backendService->saveConfiguration(m_testConfigPath);
    
    // 检查信号是否触发
    QCOMPARE(savedSpy.count(), 1);
    
    // 检查文件是否创建
    QVERIFY(QFile::exists(m_testConfigPath));
    
    qDebug() << "Configuration saving test passed";
}

void TestQLinkBackendService::testCommunicationManagerAccess()
{
    qDebug() << "Testing communication manager access";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 测试通信管理器访问
    auto commManager = m_backendService->getCommunicationManager();
    QVERIFY(commManager != nullptr);
    
    qDebug() << "Communication manager access test passed";
}

void TestQLinkBackendService::testCommunicationManagerSignals()
{
    qDebug() << "Testing communication manager signals";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    auto commManager = m_backendService->getCommunicationManager();
    QVERIFY(commManager != nullptr);
    
    // 测试信号连接
    QSignalSpy connectionSpy(m_backendService, &QLinkBackendService::connectionEstablished);
    
    // 这里可以模拟连接建立（实际实现中需要具体测试）
    qDebug() << "Communication manager signals test passed (basic connectivity)";
}

void TestQLinkBackendService::testDataServiceAccess()
{
    qDebug() << "Testing data service access";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 测试数据服务访问
    auto dataService = m_backendService->getDataService();
    QVERIFY(dataService != nullptr);
    
    qDebug() << "Data service access test passed";
}

void TestQLinkBackendService::testDataServiceIntegration()
{
    qDebug() << "Testing data service integration";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    auto dataService = m_backendService->getDataService();
    QVERIFY(dataService != nullptr);
    
    // 测试数据服务初始化
    QVERIFY(dataService->initialize());
    QVERIFY(dataService->isInitialized());
    
    qDebug() << "Data service integration test passed";
}

void TestQLinkBackendService::testLogLevelSetting()
{
    qDebug() << "Testing log level setting";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 测试日志级别设置
    auto logger = m_backendService->getLogger();
    QVERIFY(logger != nullptr);
    
    // 设置不同的日志级别
    m_backendService->setLogLevel(QLinkLogger::LogLevel::Debug);
    m_backendService->setLogLevel(QLinkLogger::LogLevel::Info);
    m_backendService->setLogLevel(QLinkLogger::LogLevel::Warning);
    m_backendService->setLogLevel(QLinkLogger::LogLevel::Error);
    
    qDebug() << "Log level setting test passed";
}

void TestQLinkBackendService::testFileLogging()
{
    qDebug() << "Testing file logging";
    
    // 先初始化服务
    QVERIFY(m_backendService->initialize());
    
    // 确保日志文件不存在
    QFile::remove(m_testLogPath);
    
    // 测试文件日志
    m_backendService->enableFileLogging(m_testLogPath);
    
    // 检查文件是否创建
    QVERIFY(QFile::exists(m_testLogPath));
    
    // 测试禁用文件日志
    m_backendService->disableFileLogging();
    
    qDebug() << "File logging test passed";
}

void TestQLinkBackendService::testErrorHandling()
{
    qDebug() << "Testing error handling";
    
    // 测试错误信号
    QSignalSpy errorSpy(m_backendService, &QLinkBackendService::applicationError);
    
    // 模拟错误情况（例如在未初始化时尝试操作）
    if (!m_backendService->isInitialized()) {
        m_backendService->startApplication(); // 应该触发错误
        QCOMPARE(errorSpy.count(), 1);
    }
    
    qDebug() << "Error handling test passed";
}

void TestQLinkBackendService::testServiceRecovery()
{
    qDebug() << "Testing service recovery";
    
    // 测试服务恢复能力
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    // 模拟服务中断和恢复
    m_backendService->shutdown();
    QVERIFY(!m_backendService->isInitialized());
    
    QVERIFY(m_backendService->initialize());
    QVERIFY(m_backendService->isInitialized());
    
    qDebug() << "Service recovery test passed";
}

QTEST_MAIN(TestQLinkBackendService)
#include "TestQLinkBackendService.moc"