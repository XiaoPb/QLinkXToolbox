#pragma once

#ifndef QLINKQMLDATAMODEL_H
#define QLINKQMLDATAMODEL_H

#include <QObject>
#include <QAbstractListModel>
#include "QLinkFrontend.h"



class QLINKXTOOLBOX_FRONTEND_EXPORT QLinkQmlDataModel : public QAbstractListModel{
    Q_OBJECT

public:
    explicit QLinkQmlDataModel(QObject* parent = nullptr);
    virtual ~QLinkQmlDataModel();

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

#endif // QLINKQMLDATAMODEL_H