#pragma once

#ifndef QLINKCHELSEAPROTOCOLA_H
#define QLINKCHELSEAPROTOCOLA_H

#include <QObject>
#include "QLinkProtocolsInterface.h"

class QLinkChelseaProtocolA : public QLinkProtocolsInterface{
    Q_OBJECT

public:
    explicit QLinkChelseaProtocolA(QObject* parent = nullptr);
    virtual ~QLinkChelseaProtocolA();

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

#endif // QLINKCHELSEAPROTOCOLA_H
