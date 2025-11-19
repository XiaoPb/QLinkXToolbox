#pragma once

#ifndef QLINKDATASERVICE_H
#define QLINKDATASERVICE_H

#include <QObject>
#include <QSharedPointer>
#include <QByteArray>
#include <QString>
#include <QDateTime>
#include <QMap>
#include "../data/pipeline/QLinkDataPipeline.h"
#include "../data/storage/QLinkDataStorage.h"
#include "../data/models/QLinkDataModel.h"
#include "../data/models/QLinkTimeSeriesModel.h"

class QLinkDataService : public QObject
{
    Q_OBJECT

public:
    explicit QLinkDataService(QObject* parent = nullptr);
    virtual ~QLinkDataService();

    // 服务管理
    bool initialize();
    void shutdown();
    bool isInitialized() const;

    // 数据处理
    void processData(const QByteArray& data, const QString& sourceId = QString());
    void processData(const QString& data, const QString& sourceId = QString());
    
    // 数据存储
    bool saveDataToFile(const QString& filePath, const QString& format = "json");
    bool loadDataFromFile(const QString& filePath, const QString& format = "json");
    
    // 数据查询
    QList<QLinkDataModel> getRecentData(int count = 100) const;
    QList<QLinkDataModel> getDataByTimeRange(const QDateTime& start, const QDateTime& end) const;
    QList<QLinkDataModel> getDataBySource(const QString& sourceId) const;
    
    // 统计信息
    int getDataCount() const;
    int getSourceCount() const;
    QDateTime getFirstDataTime() const;
    QDateTime getLastDataTime() const;
    
    // 数据管道控制
    void enableDataPipeline();
    void disableDataPipeline();
    bool isPipelineEnabled() const;

public slots:
    // 数据接收
    void onDataReceived(const QByteArray& data, const QString& sourceId = QString());
    void onTextDataReceived(const QString& data, const QString& sourceId = QString());
    
    // 数据管理
    void clearData();
    void clearDataBySource(const QString& sourceId);
    void exportData(const QString& filePath, const QString& format = "json");
    void importData(const QString& filePath, const QString& format = "json");

signals:
    // 数据信号
    void dataReceived(const QByteArray& data, const QString& sourceId);
    void dataProcessed(const QLinkDataModel& dataModel);
    void dataStored(const QString& storageId);
    
    // 服务状态信号
    void serviceInitialized();
    void serviceShutdown();
    void dataCleared();
    
    // 错误信号
    void dataError(const QString& error);
    void storageError(const QString& error);

private:
    void initializeComponents();
    void setupConnections();
    void cleanupComponents();
    QLinkDataModel createDataModel(const QByteArray& data, const QString& sourceId);

private:
    QSharedPointer<QLinkDataPipeline> m_dataPipeline;
    QSharedPointer<QLinkDataStorage> m_dataStorage;
    QList<QLinkDataModel> m_dataCache;
    QMap<QString, QList<QLinkDataModel>> m_sourceDataMap;
    
    bool m_initialized;
    bool m_pipelineEnabled;
    int m_maxCacheSize;
};

#endif // QLINKDATASERVICE_H