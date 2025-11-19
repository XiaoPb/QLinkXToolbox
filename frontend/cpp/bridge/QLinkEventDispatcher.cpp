#include "QLinkEventDispatcher.h"
#include <QDebug>
#include <QTimer>

QLinkEventDispatcher::QLinkEventDispatcher(QObject* parent)
    : QObject(parent)
{
    qDebug() << "QLinkEventDispatcher created";
    
    // 设置定时器清理过期的事件处理器
    QTimer* cleanupTimer = new QTimer(this);
    connect(cleanupTimer, &QTimer::timeout, this, &QLinkEventDispatcher::cleanupEventHandlers);
    cleanupTimer->start(60000); // 每分钟清理一次
}

QLinkEventDispatcher::~QLinkEventDispatcher()
{
    qDebug() << "QLinkEventDispatcher destroyed";
    m_eventHandlers.clear();
}

void QLinkEventDispatcher::sendEvent(const QString& eventType, const QVariant& data)
{
    qDebug() << "Sending event:" << eventType << "data:" << data;
    emit eventSent(eventType, data);
}

void QLinkEventDispatcher::registerEventHandler(const QString& eventType, const QString& handler)
{
    if (!eventType.isEmpty() && !handler.isEmpty()) {
        m_eventHandlers[eventType] = handler;
        qDebug() << "Registered event handler for" << eventType << "->" << handler;
    }
}

void QLinkEventDispatcher::handleQmlEvent(const QString& eventType, const QVariant& data)
{
    qDebug() << "Received QML event:" << eventType << "data:" << data;
    emit eventReceived(eventType, data);
    
    // 如果有注册的处理器，可以在这里调用
    if (m_eventHandlers.contains(eventType)) {
        QString handler = m_eventHandlers[eventType];
        qDebug() << "Calling handler:" << handler << "for event:" << eventType;
        // 这里可以调用相应的处理器函数
    }
}

void QLinkEventDispatcher::cleanupEventHandlers()
{
    // 简单的清理逻辑：可以添加更复杂的过期检查
    if (m_eventHandlers.size() > 100) {
        // 如果处理器数量过多，清理一部分
        auto it = m_eventHandlers.begin();
        while (it != m_eventHandlers.end() && m_eventHandlers.size() > 50) {
            it = m_eventHandlers.erase(it);
        }
        qDebug() << "Cleaned up event handlers, current count:" << m_eventHandlers.size();
    }
}