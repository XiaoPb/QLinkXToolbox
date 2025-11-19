/**
 * @file QLinkQmlBridge.h
 * @brief QML桥接类
 * 
 * 提供QML和C++之间的桥接功能，简化数据交换和函数调用。
 */

#pragma once

#ifndef QLINKQMLBRIDGE_H
#define QLINKQMLBRIDGE_H

#include <QObject>
#include <QVariant>
#include <QJSValue>
#include <QHash>
#include "QLinkFrontend.h"



class QLINKXTOOLBOX_FRONTEND_EXPORT QLinkQmlBridge : public QObject{
    Q_OBJECT

public:
    explicit QLinkQmlBridge(QObject* parent = nullptr);
    virtual ~QLinkQmlBridge();

    /**
     * @brief 调用QML函数
     * @param functionName 函数名
     * @param args 参数列表
     * @return 调用结果
     */
    Q_INVOKABLE QVariant callQmlFunction(const QString& functionName, const QVariantList& args = QVariantList());

    /**
     * @brief 设置QML对象属性
     * @param objectName 对象名
     * @param propertyName 属性名
     * @param value 属性值
     */
    Q_INVOKABLE void setQmlProperty(const QString& objectName, const QString& propertyName, const QVariant& value);

    /**
     * @brief 获取QML对象属性
     * @param objectName 对象名
     * @param propertyName 属性名
     * @return 属性值
     */
    Q_INVOKABLE QVariant getQmlProperty(const QString& objectName, const QString& propertyName);

    /**
     * @brief 注册QML回调函数
     * @param callbackName 回调函数名
     * @param callbackFunction 回调函数
     */
    Q_INVOKABLE void registerQmlCallback(const QString& callbackName, const QJSValue& callbackFunction);

public slots:
    /**
     * @brief 处理来自QML的数据更新
     * @param data 数据
     */
    void handleDataUpdate(const QVariant& data);

    /**
     * @brief 处理来自QML的状态变化
     * @param state 状态
     */
    void handleStateChange(const QString& state);

signals:
    /**
     * @brief 数据更新信号
     * @param data 数据
     */
    void dataUpdated(const QVariant& data);

    /**
     * @brief 状态变化信号
     * @param state 状态
     */
    void stateChanged(const QString& state);

    /**
     * @brief 桥接就绪信号
     */
    void bridgeReady();

private:
    QHash<QString, QJSValue> m_qmlCallbacks; ///< QML回调函数映射

private slots:
    /**
     * @brief 初始化桥接
     */
    void initializeBridge();
};

#endif // QLINKQMLBRIDGE_H