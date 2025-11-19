#pragma once

#ifndef QLINKCARDIFFPROTOCOLC_H
#define QLINKCARDIFFPROTOCOLC_H

#include <QObject>
#include "QLinkProtocolsInterface.h"

class QLinkCardiffProtocolC : public QLinkProtocolsInterface{
    Q_OBJECT

public:
    explicit QLinkCardiffProtocolC(QObject* parent = nullptr);
    virtual ~QLinkCardiffProtocolC();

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

#endif // QLINKCARDIFFPROTOCOLC_H
