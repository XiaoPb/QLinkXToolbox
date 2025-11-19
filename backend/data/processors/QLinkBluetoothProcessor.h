#pragma once

#ifndef QLINKBLUETOOTHPROCESSOR_H
#define QLINKBLUETOOTHPROCESSOR_H

#include <QObject>

class QLinkBluetoothProcessor : public QObject{
    Q_OBJECT

public:
    explicit QLinkBluetoothProcessor(QObject* parent = nullptr);
    virtual ~QLinkBluetoothProcessor();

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

#endif // QLINKBLUETOOTHPROCESSOR_H
