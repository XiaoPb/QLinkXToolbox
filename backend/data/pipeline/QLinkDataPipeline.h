#pragma once

#ifndef QLINKDATAPIPELINE_H
#define QLINKDATAPIPELINE_H

#include <QObject>
#include <QSharedPointer>
#include <QList>
#include <QMap>
#include "../models/QLinkDataModel.h"
#include "../processors/QLinkBluetoothProcessor.h"
#include "../processors/QLinkSerialProcessor.h"
#include "QLinkDataBatcher.h"

class QLinkDataPipeline : public QObject
{
    Q_OBJECT

public:
    explicit QLinkDataPipeline(QObject* parent = nullptr);
    virtual ~QLinkDataPipeline();

    // 管道管理
    bool initialize();
    void shutdown();
    bool isInitialized() const;

    // 数据处理
    void processData(const QLinkDataModel& dataModel);
    void processBatch(const QList<QLinkDataModel>& dataModels);
    
    // 处理器管理
    bool addProcessor(const QString& processorId, QSharedPointer<QLinkICommunication> processor);
    bool removeProcessor(const QString& processorId);
    QSharedPointer<QLinkICommunication> getProcessor(const QString& processorId) const;
    
    // 批处理控制
    void enableBatching();
    void disableBatching();
    void setBatchSize(int size);
    void setBatchTimeout(int milliseconds);
    
    // 统计信息
    int getProcessedCount() const;
    int getBatchCount() const;
    int getErrorCount() const;
    
    // 过滤器设置
    void setDataFilter(const QString& filterType, const QVariant& filterValue);
    void clearDataFilter(const QString& filterType);

public slots:
    // 数据接收
    void onDataReceived(const QLinkDataModel& dataModel);
    void onBatchDataReceived(const QList<QLinkDataModel>& dataModels);
    
    // 管道控制
    void startPipeline();
    void stopPipeline();
    void pausePipeline();
    void resumePipeline();
    
    // 错误处理
    void clearErrors();
    void retryFailedData();

signals:
    // 数据处理信号
    void dataProcessed(const QLinkDataModel& dataModel);
    void batchProcessed(const QList<QLinkDataModel>& dataModels);
    void dataFiltered(const QLinkDataModel& dataModel, const QString& filterReason);
    
    // 管道状态信号
    void pipelineStarted();
    void pipelineStopped();
    void pipelinePaused();
    void pipelineResumed();
    
    // 错误信号
    void processingError(const QString& error, const QLinkDataModel& dataModel);
    void batchError(const QString& error, const QList<QLinkDataModel>& dataModels);

private:
    void initializeProcessors();
    void setupConnections();
    void cleanupProcessors();
    bool applyFilters(const QLinkDataModel& dataModel);
    void processWithProcessors(const QLinkDataModel& dataModel);

private:
    QSharedPointer<QLinkDataBatcher> m_dataBatcher;
    QMap<QString, QSharedPointer<QLinkICommunication>> m_processors;
    QMap<QString, QVariant> m_dataFilters;
    
    bool m_initialized;
    bool m_pipelineRunning;
    bool m_pipelinePaused;
    bool m_batchingEnabled;
    
    int m_processedCount;
    int m_batchCount;
    int m_errorCount;
};

#endif // QLINKDATAPIPELINE_H