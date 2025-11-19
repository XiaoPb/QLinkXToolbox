#pragma once

#ifndef TESTQLINKDATASERVICE_H
#define TESTQLINKDATASERVICE_H

#include <QObject>
#include <QTest>
#include <QDateTime>
#include <QList>
#include <QString>
#include "../../backend/services/QLinkDataService.h"

/**
 * @brief QLinkDataService的单元测试类
 * 
 * 测试QLinkDataService的各种功能，包括：
 * - 服务初始化和关闭
 * - 数据处理和过滤
 * - 数据保存和加载
 * - 数据查询和统计
 * - 错误处理
 */
class TestQLinkDataService : public QObject
{
    Q_OBJECT

public:
    explicit TestQLinkDataService(QObject *parent = nullptr);

private slots:
    // 测试用例设置和清理
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    // 服务生命周期测试
    void testServiceInitialization();
    void testServiceShutdown();
    void testServiceReinitialization();

    // 数据处理测试
    void testDataProcessing();
    void testTextDataProcessing();
    void testBatchDataProcessing();
    void testDataFiltering();

    // 数据持久化测试
    void testDataSaving();
    void testDataLoading();
    void testDataExportImport();

    // 数据查询测试
    void testRecentDataQuery();
    void testTimeRangeQuery();
    void testSourceQuery();

    // 统计信息测试
    void testDataStatistics();
    void testSourceStatistics();

    // 管道控制测试
    void testPipelineControl();
    void testBatchingControl();

    // 数据管理测试
    void testDataClearing();
    void testSourceDataClearing();

    // 错误处理测试
    void testErrorHandling();
    void testInvalidDataHandling();

private:
    // 辅助方法
    QLinkDataModel createTestDataModel(const QString& sourceId = "test_source");
    QList<QLinkDataModel> createTestDataBatch(int count, const QString& sourceId = "test_source");

private:
    QLinkDataService *m_dataService;
    QString m_testDataPath;
    QString m_testExportPath;
};

#endif // TESTQLINKDATASERVICE_H