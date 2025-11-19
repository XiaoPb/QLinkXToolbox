#include "QLinkSerialConfig.h"
#include <QDebug>

QLinkSerialConfig::QLinkSerialConfig(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkSerialConfig created";
}

QLinkSerialConfig::~QLinkSerialConfig()
{
    qDebug() << "QLinkSerialConfig destroyed";
}

// TODO: 实现类方法
