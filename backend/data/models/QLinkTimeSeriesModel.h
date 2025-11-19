#pragma once

#ifndef QLINKTIMESERIESMODEL_H
#define QLINKTIMESERIESMODEL_H

#include <QObject>

class QLinkTimeSeriesModel : public QObject{
    Q_OBJECT

public:
    explicit QLinkTimeSeriesModel(QObject* parent = nullptr);
    virtual ~QLinkTimeSeriesModel();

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

#endif // QLINKTIMESERIESMODEL_H
