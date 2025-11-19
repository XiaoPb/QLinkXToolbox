#pragma once

#ifndef QLINKBLUETOOTHCONTROLLER_H
#define QLINKBLUETOOTHCONTROLLER_H

#include <QObject>

class QLinkBluetoothController : public QObject{
    Q_OBJECT

public:
    explicit QLinkBluetoothController(QObject* parent = nullptr);
    virtual ~QLinkBluetoothController();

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

#endif // QLINKBLUETOOTHCONTROLLER_H
