#pragma once

#ifndef QLINKLOGGER_H
#define QLINKLOGGER_H

#include <QObject>
#include <QString>
#include <QFile>

/**
 * @brief 日志级别枚举
 */
enum class LogLevel {
    Debug = 0,
    Info = 1,
    Warning = 2,
    Error = 3
};

/**
 * @brief 日志管理器类
 * 
 * 提供不同级别的日志记录功能，支持控制台和文件日志
 */
class QLinkLogger : public QObject
{
    Q_OBJECT

public:
    explicit QLinkLogger(QObject* parent = nullptr);
    virtual ~QLinkLogger();

    // 日志级别设置
    void setLogLevel(LogLevel level);
    LogLevel getLogLevel() const;

    // 文件日志控制
    void enableFileLogging(const QString& filePath);
    void disableFileLogging();
    bool isFileLoggingEnabled() const;

    // 日志记录方法
    void debug(const QString& message);
    void info(const QString& message);
    void warning(const QString& message);
    void error(const QString& message);

public slots:
    // 日志记录槽函数
    void logDebug(const QString& message);
    void logInfo(const QString& message);
    void logWarning(const QString& message);
    void logError(const QString& message);

signals:
    // 日志信号
    void logMessage(LogLevel level, const QString& message);

private:
    void writeToFile(const QString& message);
    QString formatMessage(LogLevel level, const QString& message);

private:
    LogLevel m_logLevel;
    QFile m_logFile;
    bool m_fileLoggingEnabled;
};

#endif // QLINKLOGGER_H