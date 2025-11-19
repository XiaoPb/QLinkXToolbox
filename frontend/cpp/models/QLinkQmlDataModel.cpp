
#include "QLinkQmlDataModel.h"
#include <QDebug>

QLinkQmlDataModel::QLinkQmlDataModel(QObject* parent)
    : QAbstractListModel(parent){
    qDebug() << "QLinkQmlDataModel created";
}

QLinkQmlDataModel::~QLinkQmlDataModel()
{
    qDebug() << "QLinkQmlDataModel destroyed";
}

// TODO: 实现类方法
