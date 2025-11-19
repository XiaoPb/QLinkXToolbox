#include "QLinkLogger.h"
#include <QDebug>
#include <QDateTime>
#include <QTextStream>

QLinkLogger::QLinkLogger(QObject* parent)
    : QObject(parent)
    , m_logLevel(LogLevel::Info)
    , m_fileLoggingEnabled(false)
{
    qDebug() << "QLinkLogger created";
}

QLinkLogger::~QLinkLogger()
{
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    qDebug() << "QLinkLogger destroyed";
}

void QLinkLogger::setLogLevel(LogLevel level)
{
    m_logLevel = level;
}

LogLevel QLinkLogger::getLogLevel() const
{
    return m_logLevel;
}

void QLinkLogger::enableFileLogging(const QString& filePath)
{
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    
    m_logFile.setFileName(filePath);
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        m_fileLoggingEnabled = true;
        qDebug() << "File logging enabled:" << filePath;
    } else {
        m_fileLoggingEnabled = false;
        qWarning() << "Failed to enable file logging:" << filePath;
    }
}

void QLinkLogger::disableFileLogging()
{
    if (m_logFile.isOpen()) {
        m_logFile.close();
    }
    m_fileLoggingEnabled = false;
    qDebug() << "File logging disabled";
}

bool QLinkLogger::isFileLoggingEnabled() const
{
    return m_fileLoggingEnabled;
}

void QLinkLogger::debug(const QString& message)
{
    if (static_cast<int>(m_logLevel) <= static_cast<int>(LogLevel::Debug)) {
        QString formatted = formatMessage(LogLevel::Debug, message);
        qDebug().noquote() << formatted;
        writeToFile(formatted);
        emit logMessage(LogLevel::Debug, message);
    }
}

void QLinkLogger::info(const QString& message)
{
    if (static_cast<int>(m_logLevel) <= static_cast<int>(LogLevel::Info)) {
        QString formatted = formatMessage(LogLevel::Info, message);
        qInfo().noquote() << formatted;
        writeToFile(formatted);
        emit logMessage(LogLevel::Info, message);
    }
}

void QLinkLogger::warning(const QString& message)
{
    if (static_cast<int>(m_logLevel) <= static_cast<int>(LogLevel::Warning)) {
        QString formatted = formatMessage(LogLevel::Warning, message);
        qWarning().noquote() << formatted;
        writeToFile(formatted);
        emit logMessage(LogLevel::Warning, message);
    }
}

void QLinkLogger::error(const QString& message)
{
    if (static_cast<int>(m_logLevel) <= static_cast<int>(LogLevel::Error)) {
        QString formatted = formatMessage(LogLevel::Error, message);
        qCritical().noquote() << formatted;
        writeToFile(formatted);
        emit logMessage(LogLevel::Error, message);
    }
}

void QLinkLogger::logDebug(const QString& message)
{
    debug(message);
}

void QLinkLogger::logInfo(const QString& message)
{
    info(message);
}

void QLinkLogger::logWarning(const QString& message)
{
    warning(message);
}

void QLinkLogger::logError(const QString& message)
{
    error(message);
}

void QLinkLogger::writeToFile(const QString& message)
{
    if (m_fileLoggingEnabled && m_logFile.isOpen()) {
        QTextStream stream(&m_logFile);
        stream << message << "\n";
        stream.flush();
    }
}

QString QLinkLogger::formatMessage(LogLevel level, const QString& message)
{
    QString levelStr;
    switch (level) {
    case LogLevel::Debug:
        levelStr = "DEBUG";
        break;
    case LogLevel::Info:
        levelStr = "INFO";
        break;
    case LogLevel::Warning:
        levelStr = "WARNING";
        break;
    case LogLevel::Error:
        levelStr = "ERROR";
        break;
    default:
        levelStr = "UNKNOWN";
        break;
    }
    
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    return QString("[%1] [%2] %3").arg(timestamp, levelStr, message);
}

// TODO: 实现类方法