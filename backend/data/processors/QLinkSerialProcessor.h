#pragma once

#ifndef QLINKSERIALPROCESSOR_H
#define QLINKSERIALPROCESSOR_H

#include <QObject>

class QLinkSerialProcessor : public QObject{
    Q_OBJECT

public:
    explicit QLinkSerialProcessor(QObject* parent = nullptr);
    virtual ~QLinkSerialProcessor();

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

#endif // QLINKSERIALPROCESSOR_H
