
#include "QLinkDeviceListModel.h"
#include <QDebug>

QLinkDeviceListModel::QLinkDeviceListModel(QObject* parent)
    : QAbstractListModel(parent){
    qDebug() << "QLinkDeviceListModel created";
}

QLinkDeviceListModel::~QLinkDeviceListModel()
{
    qDebug() << "QLinkDeviceListModel destroyed";
}

// TODO: 实现类方法
