#pragma once

#ifndef QLINKCOMMUNICATIONTYPES_H
#define QLINKCOMMUNICATIONTYPES_H

#include <QObject>

class QLinkCommunicationTypes : public QObject{
    Q_OBJECT

public:
    explicit QLinkCommunicationTypes(QObject* parent = nullptr);
    virtual ~QLinkCommunicationTypes();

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

#endif // QLINKCOMMUNICATIONTYPES_H