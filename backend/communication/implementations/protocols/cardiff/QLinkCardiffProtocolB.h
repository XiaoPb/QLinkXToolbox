#pragma once

#ifndef QLINKCARDIFFPROTOCOLB_H
#define QLINKCARDIFFPROTOCOLB_H

#include <QObject>
#include "QLinkProtocolsInterface.h"

class QLinkCardiffProtocolB : public QLinkProtocolsInterface{
    Q_OBJECT

public:
    explicit QLinkCardiffProtocolB(QObject* parent = nullptr);
    virtual ~QLinkCardiffProtocolB();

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

#endif // QLINKCARDIFFPROTOCOLB_H
