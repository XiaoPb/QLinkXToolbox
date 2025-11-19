#include "QLinkDataPipeline.h"
#include <QDebug>
#include <QTimer>
#include <algorithm>

QLinkDataPipeline::QLinkDataPipeline(QObject* parent)
    : QObject(parent)
    , m_initialized(false)
    , m_pipelineRunning(false)
    , m_pipelinePaused(false)
    , m_batchingEnabled(false)
    , m_processedCount(0)
    , m_batchCount(0)
    , m_errorCount(0)
{
    qDebug() << "QLinkDataPipeline created";
}

QLinkDataPipeline::~QLinkDataPipeline()
{
    qDebug() << "QLinkDataPipeline destroyed";
    shutdown();
}

bool QLinkDataPipeline::initialize()
{
    if (m_initialized) {
        qWarning() << "Data pipeline already initialized";
        return true;
    }
    
    try {
        initializeProcessors();
        setupConnections();
        
        m_initialized = true;
        qDebug() << "Data pipeline initialized successfully";
        return true;
    } catch (const std::exception& e) {
        qCritical() << "Failed to initialize data pipeline:" << e.what();
        return false;
    }
}

void QLinkDataPipeline::shutdown()
{
    if (!m_initialized) {
        return;
    }
    
    stopPipeline();
    cleanupProcessors();
    
    m_initialized = false;
    qDebug() << "Data pipeline shutdown completed";
}

bool QLinkDataPipeline::isInitialized() const
{
    return m_initialized;
}

void QLinkDataPipeline::processData(const QLinkDataModel& dataModel)
{
    if (!m_initialized || !m_pipelineRunning || m_pipelinePaused) {
        qWarning() << "Data pipeline not ready for processing";
        return;
    }
    
    // 应用过滤器
    if (!applyFilters(dataModel)) {
        qDebug() << "Data filtered out:" << dataModel.sourceId;
        return;
    }
    
    // 批处理或直接处理
    if (m_batchingEnabled && m_dataBatcher) {
        m_dataBatcher->addData(dataModel);
    } else {
        processWithProcessors(dataModel);
    }
    
    m_processedCount++;
    emit dataProcessed(dataModel);
    
    qDebug() << "Data processed:" << dataModel.size << "bytes from source:" << dataModel.sourceId;
}

void QLinkDataPipeline::processBatch(const QList<QLinkDataModel>& dataModels)
{
    if (!m_initialized || !m_pipelineRunning || m_pipelinePaused) {
        qWarning() << "Data pipeline not ready for batch processing";
        return;
    }
    
    for (const auto& dataModel : dataModels) {
        if (applyFilters(dataModel)) {
            processWithProcessors(dataModel);
        }
    }
    
    m_batchCount++;
    m_processedCount += dataModels.size();
    emit batchProcessed(dataModels);
    
    qDebug() << "Batch processed:" << dataModels.size() << "data models";
}

bool QLinkDataPipeline::addProcessor(const QString& processorId, QSharedPointer<QLinkICommunication> processor)
{
    if (!processor) {
        qWarning() << "Cannot add null processor";
        return false;
    }
    
    if (m_processors.contains(processorId)) {
        qWarning() << "Processor already exists:" << processorId;
        return false;
    }
    
    m_processors[processorId] = processor;
    qDebug() << "Processor added:" << processorId;
    return true;
}

bool QLinkDataPipeline::removeProcessor(const QString& processorId)
{
    if (!m_processors.contains(processorId)) {
        qWarning() << "Processor not found:" << processorId;
        return false;
    }
    
    m_processors.remove(processorId);
    qDebug() << "Processor removed:" << processorId;
    return true;
}

QSharedPointer<QLinkICommunication> QLinkDataPipeline::getProcessor(const QString& processorId) const
{
    return m_processors.value(processorId, nullptr);
}

void QLinkDataPipeline::enableBatching()
{
    if (m_batchingEnabled) {
        return;
    }
    
    if (m_dataBatcher) {
        m_batchingEnabled = true;
        qDebug() << "Batching enabled";
    }
}

void QLinkDataPipeline::disableBatching()
{
    if (!m_batchingEnabled) {
        return;
    }
    
    m_batchingEnabled = false;
    qDebug() << "Batching disabled";
}

void QLinkDataPipeline::setBatchSize(int size)
{
    if (m_dataBatcher) {
        m_dataBatcher->setBatchSize(size);
        qDebug() << "Batch size set to:" << size;
    }
}

void QLinkDataPipeline::setBatchTimeout(int milliseconds)
{
    if (m_dataBatcher) {
        m_dataBatcher->setBatchTimeout(milliseconds);
        qDebug() << "Batch timeout set to:" << milliseconds << "ms";
    }
}

int QLinkDataPipeline::getProcessedCount() const
{
    return m_processedCount;
}

int QLinkDataPipeline::getBatchCount() const
{
    return m_batchCount;
}

int QLinkDataPipeline::getErrorCount() const
{
    return m_errorCount;
}

void QLinkDataPipeline::setDataFilter(const QString& filterType, const QVariant& filterValue)
{
    m_dataFilters[filterType] = filterValue;
    qDebug() << "Data filter set:" << filterType << "="