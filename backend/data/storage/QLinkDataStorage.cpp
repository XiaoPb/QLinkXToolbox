#include "QLinkDataStorage.h"
#include <QDebug>

QLinkDataStorage::QLinkDataStorage(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkDataStorage created";
}

QLinkDataStorage::~QLinkDataStorage()
{
    qDebug() << "QLinkDataStorage destroyed";
}

// TODO: 实现类方法
