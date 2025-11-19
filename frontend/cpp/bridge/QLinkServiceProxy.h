#pragma once

#ifndef QLINKSERVICEPROXY_H
#define QLINKSERVICEPROXY_H

#include <QObject>
#include "QLinkFrontend.h"



class QLINKXTOOLBOX_FRONTEND_EXPORT QLinkServiceProxy : public QObject{
    Q_OBJECT

public:
    explicit QLinkServiceProxy(QObject* parent = nullptr);
    virtual ~QLinkServiceProxy();

    // TODO: 添加公共方法

public slots:
    // TODO: 添加公共槽函数

signals:
    // TODO: 添加信号

private:
    // TODO: 添加私有成员

private slots:
    // TODO: 添加私有槽函数
};

#endif // QLINKSERVICEPROXY_H
