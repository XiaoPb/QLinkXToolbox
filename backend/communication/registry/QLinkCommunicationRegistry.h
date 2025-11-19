#pragma once

#ifndef QLINKCOMMUNICATIONREGISTRY_H
#define QLINKCOMMUNICATIONREGISTRY_H

#include <QObject>

class QLinkCommunicationRegistry : public QObject{
    Q_OBJECT

public:
    explicit QLinkCommunicationRegistry(QObject* parent = nullptr);
    virtual ~QLinkCommunicationRegistry();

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

#endif // QLINKCOMMUNICATIONREGISTRY_H
