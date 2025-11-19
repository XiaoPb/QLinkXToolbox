/**
 * @file QLinkEventDispatcher.h
 * @brief 事件分发器类
 * 
 * 负责在QML和C++之间进行事件分发和通信。
 */

#pragma once

#ifndef QLINKEVENTDISPATCHER_H
#define QLINKEVENTDISPATCHER_H

#include <QObject>
#include <QVariant>
#include <QHash>
#include "QLinkFrontend.h"



class QLINKXTOOLBOX_FRONTEND_EXPORT QLinkEventDispatcher : public QObject{
    Q_OBJECT

public:
    explicit QLinkEventDispatcher(QObject* parent = nullptr);
    virtual ~QLinkEventDispatcher();

    /**
     * @brief 发送事件到QML
     * @param eventType 事件类型
     * @param data 事件数据
     */
    Q_INVOKABLE void sendEvent(const QString& eventType, const QVariant& data = QVariant());

    /**
     * @brief 注册事件处理器
     * @param eventType 事件类型
     * @param handler 处理器函数名
     */
    Q_INVOKABLE void registerEventHandler(const QString& eventType, const QString& handler);

public slots:
    /**
     * @brief 处理来自QML的事件
     * @param eventType 事件类型
     * @param data 事件数据
     */
    void handleQmlEvent(const QString& eventType, const QVariant& data);

signals:
    /**
     * @brief 事件发送信号
     * @param eventType 事件类型
     * @param data 事件数据
     */
    void eventSent(const QString& eventType, const QVariant& data);

    /**
     * @brief 事件接收信号
     * @param eventType 事件类型
     * @param data 事件数据
     */
    void eventReceived(const QString& eventType, const QVariant& data);

private:
    QHash<QString, QString> m_eventHandlers; ///< 事件处理器映射

private slots:
    /**
     * @brief 清理过期的事件处理器
     */
    void cleanupEventHandlers();
};

#endif // QLINKEVENTDISPATCHER_H