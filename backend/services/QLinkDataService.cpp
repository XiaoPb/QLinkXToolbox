#include "QLinkDataService.h"
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <algorithm>

QLinkDataService::QLinkDataService(QObject* parent)
    : QObject(parent)
    , m_initialized(false)
    , m_pipelineEnabled(false)
    , m_maxCacheSize(1000)
{
    qDebug() << "QLinkDataService created";
}

QLinkDataService::~QLinkDataService()
{
    qDebug() << "QLinkDataService destroyed";
    shutdown();
}

bool QLinkDataService::initialize()
{
    if (m_initialized) {
        qWarning() << "Data service already initialized";
        return true;
    }
    
    try {
        initializeComponents();
        setupConnections();
        
        m_initialized = true;
        emit serviceInitialized();
        
        qDebug() << "Data service initialized successfully";
        return true;
    } catch (const std::exception& e) {
        qCritical() << "Failed to initialize data service:" << e.what();
        emit dataError(QString("Initialization failed: %1").arg(e.what()));
        return false;
    }
}

void QLinkDataService::shutdown()
{
    if (!m_initialized) {
        return;
    }
    
    disableDataPipeline();
    cleanupComponents();
    
    m_initialized = false;
    emit serviceShutdown();
    
    qDebug() << "Data service shutdown completed";
}

bool QLinkDataService::isInitialized() const
{
    return m_initialized;
}

void QLinkDataService::processData(const QByteArray& data, const QString& sourceId)
{
    if (!m_initialized) {
        qWarning() << "Data service not initialized";
        return;
    }
    
    QLinkDataModel dataModel = createDataModel(data, sourceId);
    
    // 添加到缓存
    m_dataCache.append(dataModel);
    
    // 添加到源数据映射
    if (!sourceId.isEmpty()) {
        m_sourceDataMap[sourceId].append(dataModel);
    }
    
    // 限制缓存大小
    if (m_dataCache.size() > m_maxCacheSize) {
        m_dataCache.removeFirst();
    }
    
    // 处理数据管道
    if (m_pipelineEnabled && m_dataPipeline) {
        m_dataPipeline->processData(dataModel);
    }
    
    emit dataProcessed(dataModel);
    qDebug() << "Data processed:" << data.size() << "bytes from source:" << sourceId;
}

void QLinkDataService::processData(const QString& data, const QString& sourceId)
{
    processData(data.toUtf8(), sourceId);
}

bool QLinkDataService::saveDataToFile(const QString& filePath, const QString& format)
{
    if (!m_initialized) {
        qWarning() << "Data service not initialized";
        return false;
    }
    
    if (format.toLower() == "json") {
        QJsonArray jsonArray;
        for (const auto& dataModel : m_dataCache) {
            QJsonObject jsonObj;
            jsonObj["timestamp"] = dataModel.timestamp.toString(Qt::ISODate);
            jsonObj["sourceId"] = dataModel.sourceId;
            jsonObj["data"] = QString(dataModel.data.toHex());
            jsonObj["size"] = dataModel.size;
            jsonArray.append(jsonObj);
        }
        
        QJsonDocument doc(jsonArray);
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly)) {
            file.write(doc.toJson());
            file.close();
            emit dataStored(filePath);
            qDebug() << "Data saved to:" << filePath;
            return true;
        } else {
            emit storageError(QString("Failed to open file: %1").arg(filePath));
            qWarning() << "Failed to open file:" << filePath;
            return false;
        }
    }
    
    emit storageError(QString("Unsupported format: %1").arg(format));
    return false;
}

bool QLinkDataService::loadDataFromFile(const QString& filePath, const QString& format)
{
    if (!m_initialized) {
        qWarning() << "Data service not initialized";
        return false;
    }
    
    if (format.toLower() == "json") {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray fileData = file.readAll();
            file.close();
            
            QJsonDocument doc = QJsonDocument::fromJson(fileData);
            if (doc.isArray()) {
                QJsonArray jsonArray = doc.array();
                for (const auto& jsonValue : jsonArray) {
                    if (jsonValue.isObject()) {
                        QJsonObject jsonObj = jsonValue.toObject();
                        QLinkDataModel dataModel;
                        dataModel.timestamp = QDateTime::fromString(jsonObj["timestamp"].toString(), Qt::ISODate);
                        dataModel.sourceId = jsonObj["sourceId"].toString();
                        dataModel.data = QByteArray::fromHex(jsonObj["data"].toString().toUtf8());
                        dataModel.size = jsonObj["size"].toInt();
                        
                        m_dataCache.append(dataModel);
                        if (!dataModel.sourceId.isEmpty()) {
                            m_sourceDataMap[dataModel.sourceId].append(dataModel);
                        }
                    }
                }
                
                qDebug() << "Data loaded from:" << filePath << "count:" << jsonArray.size();
                return true;
            }
        } else {
            emit storageError(QString("Failed to open file: %1").arg(filePath));
            qWarning() << "Failed to open file:" << filePath;
            return false;
        }
    }
    
    emit storageError(QString("Unsupported format: %1").arg(format));
    return false;
}

QList<QLinkDataModel> QLinkDataService::getRecentData(int count) const
{
    int startIndex = qMax(0, m_dataCache.size() - count);
    return m_dataCache.mid(startIndex);
}

QList<QLinkDataModel> QLinkDataService::getDataByTimeRange(const QDateTime& start, const QDateTime& end) const
{
    QList<QLinkDataModel> result;
    for (const auto& dataModel : m_dataCache) {
        if (dataModel.timestamp >= start && dataModel.timestamp <= end) {
            result.append(dataModel);
        }
    }
    return result;
}

QList<QLinkDataModel> QLinkDataService::getDataBySource(const QString& sourceId) const
{
    return m_sourceDataMap.value(sourceId);
}

int QLinkDataService::getDataCount() const
{
    return m_dataCache.size();
}

int QLinkDataService::getSourceCount() const
{
    return m_sourceDataMap.size();
}

QDateTime QLinkDataService::getFirstDataTime() const
{
    if (m_dataCache.isEmpty()) {
        return QDateTime();
    }
    return m_dataCache.first().timestamp;
}

QDateTime QLinkDataService::getLastDataTime() const
{
    if (m_dataCache.isEmpty()) {
        return QDateTime();
    }
    return m_dataCache.last().timestamp;
}

void QLinkDataService::enableDataPipeline()
{
    if (m_pipelineEnabled) {
        return;
    }
    
    if (m_dataPipeline) {
        m_pipelineEnabled = true;
        qDebug() << "Data pipeline enabled";
    }
}

void QLinkDataService::disableDataPipeline()
{
    if (!m_pipelineEnabled) {
        return;
    }
    
    m_pipelineEnabled = false;
    qDebug() << "Data pipeline disabled";
}

bool QLinkDataService::isPipelineEnabled() const
{
    return m_pipelineEnabled;
}

void QLinkDataService::onDataReceived(const QByteArray& data, const QString& sourceId)
{
    processData(data, sourceId);
}

void QLinkDataService::onTextDataReceived(const QString& data, const QString& sourceId)
{
    processData(data, sourceId);
}

void QLinkDataService::clearData()
{
    m_dataCache.clear();
    m_sourceDataMap.clear();
    emit dataCleared();
    qDebug() << "All data cleared";
}

void QLinkDataService::clearDataBySource(const QString& sourceId)
{
    if (m_sourceDataMap.contains(sourceId)) {
        m_sourceDataMap.remove(sourceId);
        
        // 从缓存中移除该源的数据
        m_dataCache.erase(std::remove_if(m_dataCache.begin(), m_dataCache.end(),
            [sourceId](const QLinkDataModel& model) {
                return model.sourceId == sourceId;
            }), m_dataCache.end());
        
        qDebug() << "Data cleared for source:" << sourceId;
    }
}

void QLinkDataService::exportData(const QString& filePath, const QString& format)
{
    saveDataToFile(filePath, format);
}

void QLinkDataService::importData(const QString& filePath, const QString& format)
{
    loadDataFromFile(filePath, format);
}

void QLinkDataService::initializeComponents()
{
    m_dataPipeline = QSharedPointer<QLinkDataPipeline>::create(this);
    m_dataStorage = QSharedPointer<QLinkDataStorage>::create(this);
    
    qDebug() << "Data service components initialized";
}

void QLinkDataService::setupConnections()
{
    if (m_dataPipeline) {
        connect(m_dataPipeline.data(), &QLinkDataPipeline::dataProcessed,
                this, [this](const QLinkDataModel& dataModel) {
                    qDebug() << "Data processed by pipeline:" << dataModel.size << "bytes";
                });
    }
    
    qDebug() << "Data service connections established";
}

void QLinkDataService::cleanupComponents()
{
    m_dataPipeline.reset();
    m_dataStorage.reset();
    
    qDebug() << "Data service components cleaned up";
}

QLinkDataModel QLinkDataService::createDataModel(const QByteArray& data, const QString& sourceId)
{
    QLinkDataModel dataModel;
    dataModel.timestamp = QDateTime::currentDateTime();
    dataModel.sourceId = sourceId.isEmpty() ? QString("unknown") : sourceId;
    dataModel.data = data;
    dataModel.size = data.size();
    
    return dataModel;
}