#include "QLinkBackendService.h"
#include <QDebug>
#include <QCoreApplication>

QLinkBackendService::QLinkBackendService(QObject* parent)
    : QObject(parent)
    , m_initialized(false)
    , m_running(false)
{
    qDebug() << "QLinkBackendService created";
}

QLinkBackendService::~QLinkBackendService()
{
    qDebug() << "QLinkBackendService destroyed";
    shutdown();
}

bool QLinkBackendService::initialize()
{
    if (m_initialized) {
        qWarning() << "Backend service already initialized";
        return true;
    }
    
    try {
        initializeServices();
        setupConnections();
        
        m_initialized = true;
        emit serviceInitialized();
        
        qDebug() << "Backend service initialized successfully";
        return true;
    } catch (const std::exception& e) {
        qCritical() << "Failed to initialize backend service:" << e.what();
        emit applicationError(QString("Initialization failed: %1").arg(e.what()));
        return false;
    }
}

void QLinkBackendService::shutdown()
{
    if (!m_initialized) {
        return;
    }
    
    stopApplication();
    cleanupServices();
    
    m_initialized = false;
    emit serviceShutdown();
    
    qDebug() << "Backend service shutdown completed";
}

bool QLinkBackendService::isInitialized() const
{
    return m_initialized;
}

QSharedPointer<QLinkCommunicationManager> QLinkBackendService::getCommunicationManager() const
{
    return m_communicationManager;
}

QSharedPointer<QLinkDataService> QLinkBackendService::getDataService() const
{
    return m_dataService;
}

QSharedPointer<QLinkConfigManager> QLinkBackendService::getConfigManager() const
{
    return m_configManager;
}

QSharedPointer<QLinkLogger> QLinkBackendService::getLogger() const
{
    return m_logger;
}

QString QLinkBackendService::getApplicationVersion() const
{
    return QString("1.0.0");
}

QString QLinkBackendService::getApplicationName() const
{
    return QString("GLinkX Toolbox");
}

bool QLinkBackendService::isRunning() const
{
    return m_running;
}

void QLinkBackendService::startApplication()
{
    if (!m_initialized) {
        qWarning() << "Cannot start application: backend service not initialized";
        emit applicationError("Backend service not initialized");
        return;
    }
    
    if (m_running) {
        qWarning() << "Application already running";
        return;
    }
    
    m_running = true;
    emit applicationStarted();
    
    qDebug() << "Application started";
}

void QLinkBackendService::stopApplication()
{
    if (!m_running) {
        return;
    }
    
    m_running = false;
    emit applicationStopped();
    
    qDebug() << "Application stopped";
}

void QLinkBackendService::restartApplication()
{
    stopApplication();
    startApplication();
}

void QLinkBackendService::loadConfiguration(const QString& configPath)
{
    if (!m_configManager) {
        qWarning() << "Configuration manager not available";
        emit configurationError("Configuration manager not available");
        return;
    }
    
    if (m_configManager->loadConfiguration(configPath)) {
        emit configurationLoaded();
        qDebug() << "Configuration loaded from:" << configPath;
    } else {
        emit configurationError(QString("Failed to load configuration from %1").arg(configPath));
        qWarning() << "Failed to load configuration from:" << configPath;
    }
}

void QLinkBackendService::saveConfiguration(const QString& configPath)
{
    if (!m_configManager) {
        qWarning() << "Configuration manager not available";
        emit configurationError("Configuration manager not available");
        return;
    }
    
    if (m_configManager->saveConfiguration(configPath)) {
        emit configurationSaved();
        qDebug() << "Configuration saved to:" << configPath;
    } else {
        emit configurationError(QString("Failed to save configuration to %1").arg(configPath));
        qWarning() << "Failed to save configuration to:" << configPath;
    }
}

void QLinkBackendService::setLogLevel(QLinkLogger::LogLevel level)
{
    if (m_logger) {
        m_logger->setLogLevel(level);
        qDebug() << "Log level set to:" << static_cast<int>(level);
    }
}

void QLinkBackendService::enableFileLogging(const QString& logPath)
{
    if (m_logger) {
        m_logger->enableFileLogging(logPath);
        qDebug() << "File logging enabled:" << logPath;
    }
}

void QLinkBackendService::disableFileLogging()
{
    if (m_logger) {
        m_logger->disableFileLogging();
        qDebug() << "File logging disabled";
    }
}

void QLinkBackendService::initializeServices()
{
    // 初始化配置管理器
    m_configManager = QSharedPointer<QLinkConfigManager>::create(this);
    
    // 初始化日志管理器
    m_logger = QSharedPointer<QLinkLogger>::create(this);
    m_logger->setLogLevel(QLinkLogger::LogLevel::Info);
    
    // 初始化通信管理器
    m_communicationManager = QSharedPointer<QLinkCommunicationManager>::create(this);
    
    // 初始化数据服务
    m_dataService = QSharedPointer<QLinkDataService>::create(this);
    
    qDebug() << "All services initialized";
}

void QLinkBackendService::cleanupServices()
{
    m_dataService.reset();
    m_communicationManager.reset();
    m_logger.reset();
    m_configManager.reset();
    
    qDebug() << "All services cleaned up";
}

void QLinkBackendService::setupConnections()
{
    // 连接通信管理器信号
    if (m_communicationManager) {
        connect(m_communicationManager.data(), &QLinkCommunicationManager::connectionEstablished,
                this, [this](const QString& communicatorId) {
                    qDebug() << "Connection established:" << communicatorId;
                });
        
        connect(m_communicationManager.data(), &QLinkCommunicationManager::connectionLost,
                this, [this](const QString& communicatorId) {
                    qWarning() << "Connection lost:" << communicatorId;
                });
    }
    
    // 连接数据服务信号
    if (m_dataService) {
        connect(m_dataService.data(), &QLinkDataService::dataReceived,
                this, [this](const QByteArray& data) {
                    qDebug() << "Data received:" << data.size() << "bytes";
                });
    }
    
    qDebug() << "All signal connections established";
}