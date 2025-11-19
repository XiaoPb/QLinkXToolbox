#pragma once

#ifndef QLINKIDATAPROCESSOR_H
#define QLINKIDATAPROCESSOR_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QVariant>
#include <QMap>
#include <QList>
#include "../../shared/types/QLinkSharedTypes.h"

class QLinkIDataProcessor : public QObject
{
    Q_OBJECT

public:
    // 数据处理配置结构体
    struct ProcessingConfig {
        QString processorType;
        QLinkSharedTypes::DataFormat inputFormat;
        QLinkSharedTypes::DataFormat outputFormat;
        QMap<QString, QVariant> parameters;
        int bufferSize;
        int timeoutMs;
        bool autoStart;
        
        ProcessingConfig() : 
            inputFormat(QLinkSharedTypes::ASCII),
            outputFormat(QLinkSharedTypes::ASCII),
            bufferSize(4096), 
            timeoutMs(5000), 
            autoStart(false) {}
    };

    // 处理统计信息
    struct ProcessingStats {
        qint64 totalBytesProcessed;
        qint64 bytesProcessed;
        int totalPacketsProcessed;
        int packetsProcessed;
        int errorCount;
        int warningCount;
        QDateTime startTime;
        double processingRate; // bytes per second
        
        ProcessingStats() : 
            totalBytesProcessed(0), bytesProcessed(0),
            totalPacketsProcessed(0), packetsProcessed(0),
            errorCount(0), warningCount(0),
            startTime(QDateTime::currentDateTime()),
            processingRate(0.0) {}
    };

public:
    virtual ~QLinkIDataProcessor() = default;

    // 基本接口方法
    virtual QString getName() const = 0;
    virtual QString getDescription() const = 0;
    virtual int getVersion() const = 0;
    virtual QLinkSharedTypes::ProcessingStatus getStatus() const = 0;
    
    // 处理控制
    virtual bool startProcessing() = 0;
    virtual bool stopProcessing() = 0;
    virtual bool pauseProcessing() = 0;
    virtual bool resumeProcessing() = 0;
    virtual bool resetProcessing() = 0;
    
    // 数据处理
    virtual QByteArray processData(const QByteArray& inputData) = 0;
    virtual QList<QByteArray> processBatch(const QList<QByteArray>& inputBatch) = 0;
    virtual bool canProcess(const QByteArray& inputData) const = 0;
    
    // 配置管理
    virtual ProcessingConfig getConfig() const = 0;
    virtual bool setConfig(const ProcessingConfig& config) = 0;
    virtual bool validateConfig(const ProcessingConfig& config) const = 0;
    
    // 格式转换
    virtual QStringList getSupportedInputFormats() const = 0;
    virtual QStringList getSupportedOutputFormats() const = 0;
    virtual bool isFormatSupported(const QString& format) const = 0;
    
    // 统计信息
    virtual ProcessingStats getStatistics() const = 0;
    virtual void resetStatistics() = 0;
    
    // 错误处理
    virtual QString getLastError() const = 0;
    virtual int getLastErrorCode() const = 0;
    virtual void clearErrors() = 0;
    
    // 性能监控
    virtual double getProcessingRate() const = 0;
    virtual int getQueueSize() const = 0;
    virtual bool isQueueFull() const = 0;

signals:
    // 状态变化信号
    void statusChanged(QLinkSharedTypes::ProcessingStatus newStatus);
    void processingStarted();
    void processingStopped();
    void processingPaused();
    void processingResumed();
    void processingCompleted();
    
    // 数据处理信号
    void dataProcessed(const QByteArray& inputData, const QByteArray& outputData);
    void batchProcessed(const QList<QByteArray>& inputBatch, const QList<QByteArray>& outputBatch);
    void processingProgress(int progress); // 0-100
    
    // 错误信号
    void errorOccurred(int errorCode, const QString& errorMessage);
    void warningOccurred(const QString& warningMessage);
    
    // 性能信号
    void processingRateChanged(double rate);
    void queueSizeChanged(int size);

protected:
    explicit QLinkIDataProcessor(QObject* parent = nullptr) : QObject(parent) {}
    
    // 保护方法供子类使用
    void updateStatus(QLinkSharedTypes::ProcessingStatus newStatus);
    void addError(int errorCode, const QString& errorMessage);
    void addWarning(const QString& warningMessage);
    void updateStatistics(qint64 bytesProcessed = 0, int packetsProcessed = 0);
    void updateProcessingRate();
    
private:
    QLinkSharedTypes::ProcessingStatus m_status;
    QList<QLinkSharedTypes::ErrorInfo> m_errors;
    QList<QString> m_warnings;
    ProcessingStats m_stats;
    QDateTime m_lastUpdateTime;
    qint64 m_lastBytesProcessed;
};

#endif // QLINKIDATAPROCESSOR_H