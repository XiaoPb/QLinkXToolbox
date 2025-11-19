#pragma once

#ifndef QLINKDATASTORAGE_H
#define QLINKDATASTORAGE_H

#include <QObject>

class QLinkDataStorage : public QObject{
    Q_OBJECT

public:
    explicit QLinkDataStorage(QObject* parent = nullptr);
    virtual ~QLinkDataStorage();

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

#endif // QLINKDATASTORAGE_H
