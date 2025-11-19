#pragma once

#ifndef QLINKPROTOCOLSMANAGER_H
#define QLINKPROTOCOLSMANAGER_H

#include <QObject>

class QLinkProtocolsManager : public QObject{
    Q_OBJECT

public:
    explicit QLinkProtocolsManager(QObject* parent = nullptr);
    virtual ~QLinkProtocolsManager();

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

#endif // QLINKPROTOCOLSMANAGER_H
