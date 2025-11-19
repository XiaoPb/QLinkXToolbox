#pragma once

#ifndef QLINKDATABATCHER_H
#define QLINKDATABATCHER_H

#include <QObject>

class QLinkDataBatcher : public QObject{
    Q_OBJECT

public:
    explicit QLinkDataBatcher(QObject* parent = nullptr);
    virtual ~QLinkDataBatcher();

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

#endif // QLINKDATABATCHER_H
