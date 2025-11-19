#include "QLinkDataBatcher.h"
#include <QDebug>

QLinkDataBatcher::QLinkDataBatcher(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkDataBatcher created";
}

QLinkDataBatcher::~QLinkDataBatcher()
{
    qDebug() << "QLinkDataBatcher destroyed";
}

// TODO: 实现类方法
