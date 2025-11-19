#pragma once

#ifndef QLINKROMAPROTOCOL_H
#define QLINKROMAPROTOCOL_H

#include <QObject>
#include "QLinkProtocolsInterface.h"

class QLinkRomaProtocol : public QLinkProtocolsInterface{
    Q_OBJECT

public:
    explicit QLinkRomaProtocol(QObject* parent = nullptr);
    virtual ~QLinkRomaProtocol();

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

#endif // QLINKROMAPROTOCOL_H
