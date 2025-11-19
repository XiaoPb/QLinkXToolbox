#include "QLinkDataTypes.h"
#include <QDebug>

QLinkDataTypes::QLinkDataTypes(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkDataTypes created";
}

QLinkDataTypes::~QLinkDataTypes()
{
    qDebug() << "QLinkDataTypes destroyed";
}

// TODO: 实现类方法
