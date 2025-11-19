#include "TestQLinkDataService.h"
#include <QDebug>
#include <QSignalSpy>
#include <QTemporaryFile>
#include <QDir>
#include <QJsonDocument>
#include <QJsonObject>

void TestQLinkDataService::initTestCase()
{
    qDebug() << "Starting QLinkDataService test suite";
    
    // 创建测试目录
    QDir tempDir(QDir::tempPath());
    tempDir.mkdir("GLinkXTest");
    
    m_testDataPath = QDir::tempPath() + "/GLinkXTest/test_data.json";
    m_testExportPath = QDir::tempPath() + "/GLinkXTest/test_export.json";
    
    qDebug() << "Test data path:" << m_testDataPath;
    qDebug() << "Test export path:" << m_testExportPath;
}

void TestQLinkDataService::cleanupTestCase()
{
    qDebug() << "Cleaning up QLinkDataService test suite";
    
    // 清理测试文件
    QFile::remove(m_testDataPath);
    QFile::remove(m_testExportPath);
    
    // 清理测试目录
    QDir tempDir(QDir::tempPath());
    tempDir.rmdir("GLinkXTest");
}

void TestQLinkDataService::init()
{
    m_dataService = new QLinkDataService(this);
    QVERIFY(m_dataService != nullptr);
}

void TestQLinkDataService::cleanup()
{
    if (m_dataService) {
        m_dataService->shutdown();
        delete m_dataService;
        m_dataService = nullptr;
    }
}

QLinkDataModel TestQLinkDataService::createTestDataModel(const QString& sourceId)
{
    QLinkDataModel dataModel;
    dataModel.timestamp = QDateTime::currentDateTime();
    dataModel.sourceId = sourceId;
    dataModel.data = QByteArray("Test data content");
    dataModel.size = dataModel.data.size();
    return dataModel;
}

QList<QLinkDataModel> TestQLinkDataService::createTestDataBatch(int count, const QString& sourceId)
{
    QList<QLinkDataModel> batch;
    for (int i = 0; i < count; ++i) {
        batch.append(createTestDataModel(sourceId + QString::number(i)));
    }
    return batch;
}

void TestQLinkDataService::testServiceInitialization()
{
    qDebug() << "Testing data service initialization";
    
    // 测试初始化
    QVERIFY(!m_dataService->isInitialized());
    QVERIFY(m_dataService->initialize());
    QVERIFY(m_dataService->isInitialized());
    
    // 测试重复初始化
    QVERIFY(m_dataService->initialize()); // 应该返回true，但不重复初始化
    
    qDebug() << "Data service initialization test passed";
}

void TestQLinkDataService::testServiceShutdown()
{
    qDebug() << "Testing data service shutdown";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    QVERIFY(m_dataService->isInitialized());
    
    // 测试关闭
    m_dataService->shutdown();
    QVERIFY(!m_dataService->isInitialized());
    
    // 测试重复关闭
    m_dataService->shutdown(); // 应该安全执行
    QVERIFY(!m_dataService->isInitialized());
    
    qDebug() << "Data service shutdown test passed";
}

void TestQLinkDataService::testServiceReinitialization()
{
    qDebug() << "Testing data service reinitialization";
    
    // 初始化-关闭-重新初始化
    QVERIFY(m_dataService->initialize());
    QVERIFY(m_dataService->isInitialized());
    
    m_dataService->shutdown();
    QVERIFY(!m_dataService->isInitialized());
    
    QVERIFY(m_dataService->initialize());
    QVERIFY(m_dataService->isInitialized());
    
    qDebug() << "Data service reinitialization test passed";
}

void TestQLinkDataService::testDataProcessing()
{
    qDebug() << "Testing data processing";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试数据处理
    QSignalSpy dataSpy(m_dataService, &QLinkDataService::dataProcessed);
    
    QByteArray testData = "Test data";
    m_dataService->processData(testData, "test_source");
    
    // 检查信号是否触发
    QCOMPARE(dataSpy.count(), 1);
    
    // 检查数据统计
    QCOMPARE(m_dataService->getDataCount(), 1);
    QCOMPARE(m_dataService->getSourceCount(), 1);
    
    qDebug() << "Data processing test passed";
}

void TestQLinkDataService::testTextDataProcessing()
{
    qDebug() << "Testing text data processing";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试文本数据处理
    QSignalSpy dataSpy(m_dataService, &QLinkDataService::dataProcessed);
    
    QString testText = "Test text data";
    m_dataService->processData(testText, QString("text_source"));
    
    // 检查信号是否触发
    QCOMPARE(dataSpy.count(), 1);
    
    // 检查数据统计
    QCOMPARE(m_dataService->getDataCount(), 1);
    
    qDebug() << "Text data processing test passed";
}

void TestQLinkDataService::testBatchDataProcessing()
{
    qDebug() << "Testing batch data processing";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 创建测试数据批次
    QList<QLinkDataModel> batch = createTestDataBatch(5, "batch_source");
    
    // 测试批量处理
    for (const auto& dataModel : batch) {
        m_dataService->processData(dataModel.data, dataModel.sourceId);
    }
    
    // 检查数据统计
    QCOMPARE(m_dataService->getDataCount(), 5);
    QCOMPARE(m_dataService->getSourceCount(), 5); // 每个数据有不同源ID
    
    qDebug() << "Batch data processing test passed";
}

void TestQLinkDataService::testDataFiltering()
{
    qDebug() << "Testing data filtering";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试不同源的数据处理
    m_dataService->processData(QByteArray("data1"), QString("source1"));
    m_dataService->processData(QByteArray("data2"), QString("source2"));
    m_dataService->processData(QByteArray("data3"), QString("source1"));
    
    // 检查源数据查询
    QList<QLinkDataModel> source1Data = m_dataService->getDataBySource("source1");
    QCOMPARE(source1Data.size(), 2);
    
    QList<QLinkDataModel> source2Data = m_dataService->getDataBySource("source2");
    QCOMPARE(source2Data.size(), 1);
    
    qDebug() << "Data filtering test passed";
}

void TestQLinkDataService::testDataSaving()
{
    qDebug() << "Testing data saving";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加测试数据
    m_dataService->processData(QByteArray("test data 1"), QString("source1"));
    m_dataService->processData(QByteArray("test data 2"), QString("source2"));
    
    // 测试数据保存
    QSignalSpy storedSpy(m_dataService, &QLinkDataService::dataStored);
    
    bool saveResult = m_dataService->saveDataToFile(m_testDataPath, "json");
    QVERIFY(saveResult);
    
    // 检查信号是否触发
    QCOMPARE(storedSpy.count(), 1);
    
    // 检查文件是否创建
    QVERIFY(QFile::exists(m_testDataPath));
    
    qDebug() << "Data saving test passed";
}

void TestQLinkDataService::testDataLoading()
{
    qDebug() << "Testing data loading";
    
    // 先创建测试数据文件
    QJsonArray jsonArray;
    
    QJsonObject data1;
    data1["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    data1["sourceId"] = "loaded_source1";
    data1["data"] = QString("loaded data 1".toUtf8().toHex());
    data1["size"] = 12;
    jsonArray.append(data1);
    
    QJsonObject data2;
    data2["timestamp"] = QDateTime::currentDateTime().toString(Qt::ISODate);
    data2["sourceId"] = "loaded_source2";
    data2["data"] = QString("loaded data 2".toUtf8().toHex());
    data2["size"] = 12;
    jsonArray.append(data2);
    
    QJsonDocument doc(jsonArray);
    QFile file(m_testDataPath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    }
    
    // 初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试数据加载
    bool loadResult = m_dataService->loadDataFromFile(m_testDataPath, "json");
    QVERIFY(loadResult);
    
    // 检查加载的数据
    QCOMPARE(m_dataService->getDataCount(), 2);
    QCOMPARE(m_dataService->getSourceCount(), 2);
    
    qDebug() << "Data loading test passed";
}

void TestQLinkDataService::testDataExportImport()
{
    qDebug() << "Testing data export/import";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加测试数据
    m_dataService->processData(QByteArray("export data 1"), QString("export_source1"));
    m_dataService->processData(QByteArray("export data 2"), QString("export_source2"));
    
    int originalCount = m_dataService->getDataCount();
    
    // 测试导出
    m_dataService->exportData(m_testExportPath, "json");
    QVERIFY(QFile::exists(m_testExportPath));
    
    // 清空数据
    m_dataService->clearData();
    QCOMPARE(m_dataService->getDataCount(), 0);
    
    // 测试导入
    m_dataService->importData(m_testExportPath, "json");
    QCOMPARE(m_dataService->getDataCount(), originalCount);
    
    qDebug() << "Data export/import test passed";
}

void TestQLinkDataService::testRecentDataQuery()
{
    qDebug() << "Testing recent data query";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加多个测试数据
    for (int i = 0; i < 10; ++i) {
        m_dataService->processData(QByteArray(QString("data %1").arg(i).toUtf8()), QString("query_source"));
    }
    
    // 测试最近数据查询
    QList<QLinkDataModel> recentData = m_dataService->getRecentData(5);
    QCOMPARE(recentData.size(), 5);
    
    // 测试超过数据量的查询
    QList<QLinkDataModel> allData = m_dataService->getRecentData(20);
    QCOMPARE(allData.size(), 10);
    
    qDebug() << "Recent data query test passed";
}

void TestQLinkDataService::testTimeRangeQuery()
{
    qDebug() << "Testing time range query";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加带时间戳的数据
    QDateTime startTime = QDateTime::currentDateTime();
    
    m_dataService->processData(QByteArray("time data 1"), QString("time_source"));
    QThread::msleep(10); // 确保时间戳不同
    m_dataService->processData(QByteArray("time data 2"), QString("time_source"));
    
    QDateTime endTime = QDateTime::currentDateTime();
    
    // 测试时间范围查询
    QList<QLinkDataModel> timeRangeData = m_dataService->getDataByTimeRange(startTime, endTime);
    QCOMPARE(timeRangeData.size(), 2);
    
    qDebug() << "Time range query test passed";
}

void TestQLinkDataService::testSourceQuery()
{
    qDebug() << "Testing source query";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加不同源的数据
    m_dataService->processData(QByteArray("data1"), QString("source_a"));
    m_dataService->processData(QByteArray("data2"), QString("source_b"));
    m_dataService->processData(QByteArray("data3"), QString("source_a"));
    m_dataService->processData(QByteArray("data4"), QString("source_c"));
    
    // 测试源数据查询
    QList<QLinkDataModel> sourceAData = m_dataService->getDataBySource("source_a");
    QCOMPARE(sourceAData.size(), 2);
    
    QList<QLinkDataModel> sourceBData = m_dataService->getDataBySource("source_b");
    QCOMPARE(sourceBData.size(), 1);
    
    QList<QLinkDataModel> sourceCData = m_dataService->getDataBySource("source_c");
    QCOMPARE(sourceCData.size(), 1);
    
    // 测试不存在的源
    QList<QLinkDataModel> unknownSourceData = m_dataService->getDataBySource("unknown");
    QVERIFY(unknownSourceData.isEmpty());
    
    qDebug() << "Source query test passed";
}

void TestQLinkDataService::testDataStatistics()
{
    qDebug() << "Testing data statistics";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加测试数据
    m_dataService->processData(QByteArray("stat data 1"), QString("stat_source"));
    QThread::msleep(10);
    m_dataService->processData(QByteArray("stat data 2"), QString("stat_source"));
    
    // 测试统计信息
    QCOMPARE(m_dataService->getDataCount(), 2);
    
    QDateTime firstTime = m_dataService->getFirstDataTime();
    QDateTime lastTime = m_dataService->getLastDataTime();
    
    QVERIFY(firstTime.isValid());
    QVERIFY(lastTime.isValid());
    QVERIFY(firstTime < lastTime);
    
    qDebug() << "Data statistics test passed";
}

void TestQLinkDataService::testSourceStatistics()
{
    qDebug() << "Testing source statistics";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加多个源的数据
    m_dataService->processData(QString("data1"), QString("source_x"));
    m_dataService->processData(QString("data2"), QString("source_y"));
    m_dataService->processData(QString("data3"), QString("source_z"));
    m_dataService->processData(QString("data4"), QString("source_x"));
    
    // 测试源统计
    QCOMPARE(m_dataService->getSourceCount(), 3);
    
    qDebug() << "Source statistics test passed";
}

void TestQLinkDataService::testPipelineControl()
{
    qDebug() << "Testing pipeline control";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试管道控制
    m_dataService->enableDataPipeline();
    QVERIFY(m_dataService->isPipelineEnabled());
    
    m_dataService->disableDataPipeline();
    QVERIFY(!m_dataService->isPipelineEnabled());
    
    qDebug() << "Pipeline control test passed";
}

void TestQLinkDataService::testBatchingControl()
{
    qDebug() << "Testing batching control";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试批处理控制
    m_dataService->enableDataPipeline();
    
    // 这里可以测试批处理的具体功能
    // 实际实现中需要更详细的测试
    
    qDebug() << "Batching control test passed (basic functionality)";
}

void TestQLinkDataService::testDataClearing()
{
    qDebug() << "Testing data clearing";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加测试数据
    m_dataService->processData(QString("clear data 1"), QString("clear_source"));
    m_dataService->processData(QString("clear data 2"), QString("clear_source"));
    
    QCOMPARE(m_dataService->getDataCount(), 2);
    
    // 测试数据清除
    QSignalSpy clearedSpy(m_dataService, &QLinkDataService::dataCleared);
    m_dataService->clearData();
    
    // 检查信号是否触发
    QCOMPARE(clearedSpy.count(), 1);
    
    // 检查数据是否清除
    QCOMPARE(m_dataService->getDataCount(), 0);
    QCOMPARE(m_dataService->getSourceCount(), 0);
    
    qDebug() << "Data clearing test passed";
}

void TestQLinkDataService::testSourceDataClearing()
{
    qDebug() << "Testing source data clearing";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 添加多个源的数据
    m_dataService->processData(QString("data1"), QString("source_to_clear"));
    m_dataService->processData(QString("data2"), QString("source_to_keep"));
    m_dataService->processData(QString("data3"), QString("source_to_clear"));
    
    QCOMPARE(m_dataService->getDataCount(), 3);
    QCOMPARE(m_dataService->getSourceCount(), 2);
    
    // 测试特定源数据清除
    m_dataService->clearDataBySource("source_to_clear");
    
    // 检查数据统计
    QCOMPARE(m_dataService->getDataCount(), 1);
    QCOMPARE(m_dataService->getSourceCount(), 1);
    
    // 检查剩余数据
    QList<QLinkDataModel> remainingData = m_dataService->getDataBySource("source_to_keep");
    QCOMPARE(remainingData.size(), 1);
    
    qDebug() << "Source data clearing test passed";
}

void TestQLinkDataService::testErrorHandling()
{
    qDebug() << "Testing error handling";
    
    // 测试错误信号
    QSignalSpy errorSpy(m_dataService, &QLinkDataService::dataError);
    
    // 模拟错误情况（例如在未初始化时尝试操作）
    if (!m_dataService->isInitialized()) {
        m_dataService->processData(QString("test data"), QString("test_source")); // 应该触发错误
        QCOMPARE(errorSpy.count(), 1);
    }
    
    qDebug() << "Error handling test passed";
}

void TestQLinkDataService::testInvalidDataHandling()
{
    qDebug() << "Testing invalid data handling";
    
    // 先初始化服务
    QVERIFY(m_dataService->initialize());
    
    // 测试空数据处理
    m_dataService->processData(QByteArray(), QString("empty_source"));
    
    // 测试空源ID处理
    m_dataService->processData(QString("data with empty source"), QString());
    
    // 检查数据统计
    QCOMPARE(m_dataService->getDataCount(), 2);
    
    qDebug() << "Invalid data handling test passed";
}

QTEST_MAIN(TestQLinkDataService)
#include "TestQLinkDataService.moc"