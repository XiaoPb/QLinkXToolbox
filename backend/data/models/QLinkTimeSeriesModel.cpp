#include "QLinkTimeSeriesModel.h"
#include <QDebug>

QLinkTimeSeriesModel::QLinkTimeSeriesModel(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkTimeSeriesModel created";
}

QLinkTimeSeriesModel::~QLinkTimeSeriesModel()
{
    qDebug() << "QLinkTimeSeriesModel destroyed";
}

// TODO: 实现类方法
