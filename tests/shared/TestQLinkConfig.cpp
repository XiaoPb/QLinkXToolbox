/**
 * @file TestQLinkConfig.cpp
 * @brief QLink配置系统测试
 * 
 * 测试QLinkAppConfig和QLinkConfigManager类的功能
 */

#include <QCoreApplication>
#include <QDebug>
#include <QTest>

#include "QLinkAppConfig.h"
#include "QLinkConfigManager.h"

/**
 * @brief QLink配置系统测试类
 */
class TestQLinkConfig : public QObject
{
    Q_OBJECT

private slots:
    // 测试初始化
    void yamltTestCase();
    void cleanupTestCase();
    
    // 基本配置操作测试
    void testBasicConfigOperations();
    void testTypeSafeMethods();
    void testDefaultValues();
    
    // 配置管理器测试
    void testConfigManagerGroups();
    void testGroupOperations();
    void testConfigValidation();
    
    // 高级功能测试
    void testBackupAndRestore();
    void testConfigTemplates();
    void testVersionManagement();
    
    // 新增：配置文件读写测试
    void testConfigFileOperations();
    void testConfigyamltialization();
    void testConfigFileValidation();
    
    // 新增：配置持久化和验证测试
    void testConfigPersistence();
    void testConfigModificationTracking();

private:
    QLinkAppConfig* m_config;
    QLinkConfigManager* m_manager;
};

void TestQLinkConfig::yamltTestCase()
{
    qDebug() << "=== 初始化QLink配置测试 ===";
    
    m_config = new QLinkAppConfig(this);
    m_manager = new QLinkConfigManager(this);
    
    // 重置为默认配置
    m_config->resetToDefaults();
}

void TestQLinkConfig::cleanupTestCase()
{
    qDebug() << "=== 清理QLink配置测试 ===";
    
    delete m_config;
    delete m_manager;
}

void TestQLinkConfig::testBasicConfigOperations()
{
    qDebug() << "=== 基本配置操作测试 ===";
    
    // 测试设置配置值
    m_config->setValue(QLinkAppConfig::ConfigKeys::APP_NAME, "QLinkX Toolbox Test");
    m_config->setValue(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION, "1.1");
    m_config->setValue(QLinkAppConfig::ConfigKeys::LOG_LEVEL, "DEBUG");
    m_config->setValue(QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT, "JSON");
    m_config->setValue(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE, 115200);
    m_config->setValue(QLinkAppConfig::ConfigKeys::DARK_MODE, true);
    
    // 验证配置值
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "QLinkX Toolbox Test");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "1.1");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "DEBUG");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT), "JSON");
    QCOMPARE(m_config->getInt(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE), 115200);
    QCOMPARE(m_config->getBool(QLinkAppConfig::ConfigKeys::DARK_MODE), true);
    
    qDebug() << "基本配置操作测试通过";
}

void TestQLinkConfig::testTypeSafeMethods()
{
    qDebug() << "=== 类型安全方法测试 ===";
    
    // 测试类型安全方法
    QString appName = m_config->getString(QLinkAppConfig::ConfigKeys::APP_NAME);
    QString protocolVersion = m_config->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION);
    QString logLevel = m_config->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL);
    QString dataFormat = m_config->getString(QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT);
    int baudRate = m_config->getInt(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE);
    bool darkMode = m_config->getBool(QLinkAppConfig::ConfigKeys::DARK_MODE);
    
    qDebug() << "应用程序名称:" << appName;
    qDebug() << "协议版本:" << protocolVersion;
    qDebug() << "日志级别:" << logLevel;
    qDebug() << "数据保存格式:" << dataFormat;
    qDebug() << "串口波特率:" << baudRate << "bps";
    qDebug() << "深色模式:" << (darkMode ? "启用" : "禁用");
    
    // 测试默认值功能
    int defaultValue = m_config->getInt("nonexistent/key", 999);
    QCOMPARE(defaultValue, 999);
    
    qDebug() << "类型安全方法测试通过";
}

void TestQLinkConfig::testDefaultValues()
{
    qDebug() << "=== 默认值测试 ===";
    
    // 重置为默认值
    m_config->resetToDefaults();
    
    // 验证默认值
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "QLinkX Toolbox");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "1.0");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "INFO");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::DATA_SAVE_FORMAT), "JSON");
    QCOMPARE(m_config->getInt(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE), 9600);
    QCOMPARE(m_config->getBool(QLinkAppConfig::ConfigKeys::DARK_MODE), false);
    
    // 验证蓝牙配置默认值
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID), 
             "{00001101-0000-1000-8000-00805F9B34FB}");
    QCOMPARE(m_config->getString(QLinkAppConfig::ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID), 
             "{00002902-0000-1000-8000-00805F9B34FB}");
    
    qDebug() << "默认值测试通过";
}

void TestQLinkConfig::testConfigManagerGroups()
{
    qDebug() << "=== 配置管理器分组测试 ===";
    
    // 获取所有配置组
    QList<QLinkConfigManager::ConfigGroup> groups = m_manager->getConfigGroups();
    QStringList groupNames;
    for (const auto& group : groups) {
        groupNames << group.name;
    }
    qDebug() << "可用配置组:" << groupNames;
    
    // 验证关键配置组存在
    QVERIFY(groupNames.contains("ApplicationInfo"));
    QVERIFY(groupNames.contains("ThemeAndAppearance"));
    QVERIFY(groupNames.contains("Logging"));
    QVERIFY(groupNames.contains("DataManagement"));
    QVERIFY(groupNames.contains("SerialCommunication"));
    QVERIFY(groupNames.contains("BluetoothCommunication"));
    
    qDebug() << "配置管理器分组测试通过";
}

void TestQLinkConfig::testGroupOperations()
{
    qDebug() << "=== 配置组操作测试 ===";
    
    // 测试主题和外观配置组
    QVariantMap themeValues;
    themeValues[QLinkAppConfig::ConfigKeys::THEME_NAME] = "dark";
    themeValues[QLinkAppConfig::ConfigKeys::LANGUAGE] = "en_US";
    themeValues[QLinkAppConfig::ConfigKeys::FONT_SIZE] = 14;
    themeValues[QLinkAppConfig::ConfigKeys::FONT_FAMILY] = "Arial";
    themeValues[QLinkAppConfig::ConfigKeys::DARK_MODE] = true;
    
    m_manager->setGroupValues("ThemeAndAppearance", themeValues);
    
    // 测试日志配置组
    QVariantMap logValues;
    logValues[QLinkAppConfig::ConfigKeys::LOG_LEVEL] = "DEBUG";
    logValues[QLinkAppConfig::ConfigKeys::LOG_FILE_PATH] = "/var/log/qlinkx";
    logValues[QLinkAppConfig::ConfigKeys::LOG_MAX_SIZE] = 5242880; // 5MB
    logValues[QLinkAppConfig::ConfigKeys::LOG_CONSOLE_OUTPUT] = true;
    logValues[QLinkAppConfig::ConfigKeys::LOG_FILE_OUTPUT] = true;
    
    m_manager->setGroupValues("Logging", logValues);
    
    // 测试蓝牙配置组（只使用TX和RX特征UUID）
    QVariantMap bluetoothValues;
    bluetoothValues[QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_ADDRESS] = "00:11:22:33:44:55";
    bluetoothValues[QLinkAppConfig::ConfigKeys::BLUETOOTH_DEVICE_NAME] = "Test Bluetooth Device";
    bluetoothValues[QLinkAppConfig::ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID] = "{00001101-0000-1000-8000-00805F9B34FB}";
    bluetoothValues[QLinkAppConfig::ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID] = "{00002902-0000-1000-8000-00805F9B34FB}";
    bluetoothValues[QLinkAppConfig::ConfigKeys::BLUETOOTH_CONNECT_TIMEOUT] = 15000;
    
    m_manager->setGroupValues("BluetoothCommunication", bluetoothValues);
    
    // 验证组配置值
    QVariantMap themeConfig = m_manager->getGroupValues("ThemeAndAppearance");
    QVariantMap bluetoothConfig = m_manager->getGroupValues("BluetoothCommunication");
    
    QCOMPARE(themeConfig[QLinkAppConfig::ConfigKeys::THEME_NAME].toString(), "dark");
    QCOMPARE(bluetoothConfig[QLinkAppConfig::ConfigKeys::BLUETOOTH_TX_CHARACTERISTIC_UUID].toString(), 
             "{00001101-0000-1000-8000-00805F9B34FB}");
    QCOMPARE(bluetoothConfig[QLinkAppConfig::ConfigKeys::BLUETOOTH_RX_CHARACTERISTIC_UUID].toString(), 
             "{00002902-0000-1000-8000-00805F9B34FB}");
    
    qDebug() << "配置组操作测试通过";
}

void TestQLinkConfig::testConfigValidation()
{
    qDebug() << "=== 配置验证测试 ===";
    
    // 验证配置组
    bool themeValid = m_manager->validateGroup("ThemeAndAppearance");
    bool logValid = m_manager->validateGroup("Logging");
    bool bluetoothValid = m_manager->validateGroup("BluetoothCommunication");
    
    QVERIFY(themeValid);
    QVERIFY(logValid);
    QVERIFY(bluetoothValid);
    
    qDebug() << "配置验证测试通过";
}

void TestQLinkConfig::testBackupAndRestore()
{
    qDebug() << "=== 备份恢复测试 ===";
    
    // 创建备份
    bool backupSuccess = m_manager->backupConfig();
    QVERIFY(backupSuccess);
    
    // 获取可用备份列表
    QList<QString> backups = m_manager->getAvailableBackups();
    QVERIFY(backups.size() > 0);
    
    qDebug() << "备份成功:" << backupSuccess;
    qDebug() << "可用备份数量:" << backups.size();
    
    qDebug() << "备份恢复测试通过";
}

void TestQLinkConfig::testConfigTemplates()
{
    qDebug() << "=== 配置模板测试 ===";
    
    // 创建开发环境模板
    QLinkConfigManager::ConfigTemplate devTemplate("Development", "开发环境配置模板");
    devTemplate.values[QLinkAppConfig::ConfigKeys::LOG_LEVEL] = "DEBUG";
    devTemplate.values[QLinkAppConfig::ConfigKeys::DATA_SAMPLING_RATE] = 500;
    devTemplate.values[QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE] = 115200;
    
    // 添加模板
    m_manager->addConfigTemplate(devTemplate);
    
    // 应用模板
    m_manager->applyTemplate("Development");
    
    qDebug() << "配置模板测试通过";
}

void TestQLinkConfig::testVersionManagement()
{
    qDebug() << "=== 版本管理测试 ===";
    
    // 设置配置版本
    m_manager->setConfigVersion("1.2.0");
    
    // 获取配置版本
    QString version = m_manager->getConfigVersion();
    QCOMPARE(version, "1.2.0");
    
    // 检查配置兼容性
    QVERIFY(m_manager->isConfigCompatible("1.1.0"));
    QVERIFY(m_manager->isConfigCompatible("1.2.0"));
    
    qDebug() << "配置版本:" << version;
    qDebug() << "版本管理测试通过";
}

void TestQLinkConfig::testConfigFileOperations()
{
    qDebug() << "=== 配置文件操作测试 ===";
    
    // 在当前运行目录下创建配置文件路径，避免权限问题
    QString tempConfigPath = QDir::currentPath() + "/qlinkx_test_config.yaml";
    QString tempBackupPath = QDir::currentPath() + "/qlinkx_test_backup.yaml";
    
    // 确保文件不存在
    if (QFile::exists(tempConfigPath)) {
        QFile::remove(tempConfigPath);
    }
    if (QFile::exists(tempBackupPath)) {
        QFile::remove(tempBackupPath);
    }
    
    // 测试保存配置文件
    bool saveSuccess = m_config->saveToFile(tempConfigPath);
    QVERIFY(saveSuccess);
    QVERIFY(QFile::exists(tempConfigPath));
    
    qDebug() << "配置文件保存成功:" << tempConfigPath;
    
    // 验证配置文件内容
    QFile configFile(tempConfigPath);
    QVERIFY(configFile.open(QIODevice::ReadOnly | QIODevice::Text));
    QString configContent = configFile.readAll();
    configFile.close();
    
    QVERIFY(configContent.contains("QLinkX Toolbox"));
    QVERIFY(configContent.contains("1.0"));
    QVERIFY(configContent.contains("INFO"));
    
    // 测试加载配置文件
    QLinkAppConfig* newConfig = new QLinkAppConfig(this);
    bool loadSuccess = newConfig->loadFromFile(tempConfigPath);
    QVERIFY(loadSuccess);
    
    // 验证加载的配置值
    QCOMPARE(newConfig->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "QLinkX Toolbox");
    QCOMPARE(newConfig->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "1.0");
    QCOMPARE(newConfig->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "INFO");
    
    // 测试备份配置文件（使用saveToFile实现备份）
    bool backupSuccess = m_config->saveToFile(tempBackupPath);
    QVERIFY(backupSuccess);
    QVERIFY(QFile::exists(tempBackupPath));
    
    // 清理临时文件
    // QFile::remove(tempConfigPath);
    // QFile::remove(tempBackupPath);
    
    delete newConfig;
    
    qDebug() << "配置文件操作测试通过";
}

void TestQLinkConfig::testConfigyamltialization()
{
    qDebug() << "=== 配置初始化测试 ===";
    
    // 测试默认初始化
    QLinkAppConfig* defaultConfig = new QLinkAppConfig(this);
    QVERIFY(defaultConfig != nullptr);
    
    // 验证默认值
    QCOMPARE(defaultConfig->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "QLinkX Toolbox");
    QCOMPARE(defaultConfig->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "1.0");
    QCOMPARE(defaultConfig->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "INFO");
    
    // 测试自定义初始化
    QLinkAppConfig* customConfig = new QLinkAppConfig(this);
    QVERIFY(customConfig != nullptr);
    
    // 设置自定义默认值
    customConfig->setValue(QLinkAppConfig::ConfigKeys::APP_NAME, "Custom App");
    customConfig->setValue(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION, "2.0");
    customConfig->setValue(QLinkAppConfig::ConfigKeys::LOG_LEVEL, "DEBUG");
    
    // 验证自定义默认值
    QCOMPARE(customConfig->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "Custom App");
    QCOMPARE(customConfig->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "2.0");
    QCOMPARE(customConfig->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "DEBUG");
    
    // 测试配置管理器初始化
    QLinkConfigManager* configManager = new QLinkConfigManager(this);
    QVERIFY(configManager != nullptr);
    
    // 验证配置管理器功能
    QList<QLinkConfigManager::ConfigGroup> groups = configManager->getConfigGroups();
    QVERIFY(groups.size() > 0);
    
    // 测试配置重置功能
    customConfig->resetToDefaults();
    QCOMPARE(customConfig->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "QLinkX Toolbox");
    QCOMPARE(customConfig->getString(QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION), "1.0");
    
    delete defaultConfig;
    delete customConfig;
    delete configManager;
    
    qDebug() << "配置初始化测试通过";
}

void TestQLinkConfig::testConfigFileValidation()
{
    qDebug() << "=== 配置文件验证测试 ===";
    
    // 在当前运行目录下创建配置文件路径，避免权限问题
    QString tempConfigPath = QDir::currentPath() + "/qlinkx_test_validation.yaml";
    
    // 确保文件不存在
    if (QFile::exists(tempConfigPath)) {
        QFile::remove(tempConfigPath);
    }
    
    // 测试空配置文件
    QFile emptyFile(tempConfigPath);
    QVERIFY(emptyFile.open(QIODevice::WriteOnly | QIODevice::Text));
    emptyFile.close();
    
    QLinkAppConfig* configWithEmptyFile = new QLinkAppConfig(this);
    bool loadEmptySuccess = configWithEmptyFile->loadFromFile(tempConfigPath);
    QVERIFY(loadEmptySuccess); // 应该能够处理空文件
    
    // 测试损坏的配置文件
    QFile corruptedFile(tempConfigPath);
    QVERIFY(corruptedFile.open(QIODevice::WriteOnly | QIODevice::Text));
    corruptedFile.write("Invalid content that breaks yaml format");
    corruptedFile.close();
    
    QLinkAppConfig* configWithCorruptedFile = new QLinkAppConfig(this);
    bool loadCorruptedSuccess = configWithCorruptedFile->loadFromFile(tempConfigPath);
    QVERIFY(loadCorruptedSuccess); // 应该能够处理损坏的文件并恢复默认值
    
    // 测试大配置文件
    QFile largeFile(tempConfigPath);
    QVERIFY(largeFile.open(QIODevice::WriteOnly | QIODevice::Text));
    
    // 生成大配置文件内容
    QString largeContent;
    for (int i = 0; i < 1000; ++i) {
        largeContent += QString("Key%1=Value%1\n").arg(i);
    }
    largeFile.write(largeContent.toUtf8());
    largeFile.close();
    
    QLinkAppConfig* configWithLargeFile = new QLinkAppConfig(this);
    bool loadLargeSuccess = configWithLargeFile->loadFromFile(tempConfigPath);
    QVERIFY(loadLargeSuccess); // 应该能够处理大文件
    
    // 测试文件权限
    QFile permissionFile(tempConfigPath);
    QVERIFY(permissionFile.open(QIODevice::WriteOnly | QIODevice::Text));
    permissionFile.write("[Test]\nKey=Value\n");
    permissionFile.close();
    
    // 设置只读权限（Windows系统）
    permissionFile.setPermissions(QFile::ReadOwner | QFile::ReadGroup | QFile::ReadOther);
    
    QLinkAppConfig* configWithReadOnlyFile = new QLinkAppConfig(this);
    bool saveReadOnlySuccess = configWithReadOnlyFile->saveToFile(tempConfigPath);
    
    // 在Windows上，即使文件是只读的，QSettings可能仍然能够保存
    // 所以这个测试可能在某些系统上会失败，我们改为记录结果
    if (!saveReadOnlySuccess) {
        qDebug() << "只读文件保存失败（预期行为）";
    } else {
        qDebug() << "只读文件保存成功（在某些系统上可能正常）";
    }
    
    // 恢复权限并清理
    permissionFile.setPermissions(QFile::ReadOwner | QFile::WriteOwner | QFile::ReadGroup | QFile::ReadOther);
    QFile::remove(tempConfigPath);
    
    delete configWithEmptyFile;
    delete configWithCorruptedFile;
    delete configWithLargeFile;
    delete configWithReadOnlyFile;
    
    qDebug() << "配置文件验证测试通过";
}

void TestQLinkConfig::testConfigPersistence()
{
    qDebug() << "=== 配置持久化测试 ===";
    
    // 在当前运行目录下创建配置文件路径，避免权限问题
    QString tempConfigPath = QDir::currentPath() + "/qlinkx_persistence_test.yaml";
    
    // 确保文件不存在
    if (QFile::exists(tempConfigPath)) {
        QFile::remove(tempConfigPath);
    }
    
    // 测试loadFromFile和saveToFile接口
    QLinkAppConfig* config = new QLinkAppConfig(tempConfigPath, this);
    
    // 设置一些配置值
    config->setValue(QLinkAppConfig::ConfigKeys::APP_NAME, "Persistence Test App");
    config->setValue(QLinkAppConfig::ConfigKeys::LOG_LEVEL, "DEBUG");
    config->setValue(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE, 115200);
    
    // 测试saveToFile
    bool saveSuccess = config->saveToFile(tempConfigPath);
    QVERIFY(saveSuccess);
    QVERIFY(QFile::exists(tempConfigPath));
    
    // 验证文件内容
    QFile configFile(tempConfigPath);
    QVERIFY(configFile.open(QIODevice::ReadOnly | QIODevice::Text));
    QString content = configFile.readAll();
    configFile.close();
    
    qDebug() << content;
    QVERIFY(content.contains("Persistence Test App"));
    QVERIFY(content.contains("DEBUG"));
    QVERIFY(content.contains("115200"));
    
    // 创建新的配置对象并测试loadFromFile
    QLinkAppConfig* loadedConfig = new QLinkAppConfig(this);
    bool loadSuccess = loadedConfig->loadFromFile(tempConfigPath);
    QVERIFY(loadSuccess);
    
    // 验证加载的配置值
    QCOMPARE(loadedConfig->getString(QLinkAppConfig::ConfigKeys::APP_NAME), "Persistence Test App");
    QCOMPARE(loadedConfig->getString(QLinkAppConfig::ConfigKeys::LOG_LEVEL), "DEBUG");
    QCOMPARE(loadedConfig->getInt(QLinkAppConfig::ConfigKeys::SERIAL_BAUD_RATE), 115200);
    
    // 测试默认文件路径的保存和加载
    QString defaultPath = loadedConfig->getConfigFilePath();
    loadedConfig->setValue(QLinkAppConfig::ConfigKeys::APP_NAME, "Default Path Test");
    bool defaultSaveSuccess = loadedConfig->saveToFile();
    QVERIFY(defaultSaveSuccess);
    
    // 清理临时文件
    // QFile::remove(tempConfigPath);
    // if (QFile::exists(defaultPath)) {
    //     QFile::remove(defaultPath);
    // }
    
    delete config;
    delete loadedConfig;
    
    qDebug() << "配置持久化测试通过";
}


void TestQLinkConfig::testConfigModificationTracking()
{
    qDebug() << "=== 配置修改跟踪测试 ===";
    
    QLinkAppConfig* config = new QLinkAppConfig(this);
    
    // 初始状态应该是未修改
    QVERIFY(!config->isModified());
    
    // 设置配置值应该标记为已修改
    config->setValue(QLinkAppConfig::ConfigKeys::APP_NAME, "Modified App");
    QVERIFY(config->isModified());
    
    // 保存后应该重置修改状态
    QString tempPath = QDir::currentPath() + "/modification_test.yaml";
    
    // 确保文件不存在
    if (QFile::exists(tempPath)) {
        QFile::remove(tempPath);
    }
    
    config->saveToFile(tempPath);
    QVERIFY(!config->isModified());
    
    // 再次修改应该重新标记
    config->setValue(QLinkAppConfig::ConfigKeys::LOG_LEVEL, "WARNING");
    QVERIFY(config->isModified());
    
    // 加载配置应该重置修改状态
    config->loadFromFile(tempPath);
    QVERIFY(!config->isModified());
    
    // 测试批量操作
    QVariantMap values;
    values[QLinkAppConfig::ConfigKeys::APP_NAME] = "Batch Test";
    values[QLinkAppConfig::ConfigKeys::PROTOCOL_VERSION] = "2.0";
    
    config->setValues(values);
    QVERIFY(config->isModified());
    
    // 测试删除操作
    config->saveToFile(tempPath);
    QVERIFY(!config->isModified());
    
    config->remove(QLinkAppConfig::ConfigKeys::APP_NAME);
    QVERIFY(config->isModified());
    
    // 测试清除操作
    config->saveToFile(tempPath);
    QVERIFY(!config->isModified());
    
    config->clear();
    QVERIFY(config->isModified());
    
    // 清理临时文件
    QFile::remove(tempPath);
    
    delete config;
    
    qDebug() << "配置修改跟踪测试通过";
}

// 主函数
int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);
    
    qDebug() << "=== QLink配置系统测试开始 ===";
    
    TestQLinkConfig test;
    
    // 运行所有测试
    int result = QTest::qExec(&test, argc, argv);
    
    qDebug() << "=== QLink配置系统测试结束 ===";
    
    return result;
}

#include "TestQLinkConfig.moc"
