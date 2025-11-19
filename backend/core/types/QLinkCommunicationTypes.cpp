#include "QLinkCommunicationTypes.h"
#include <QDebug>

QLinkCommunicationTypes::QLinkCommunicationTypes(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkCommunicationTypes created";
}

QLinkCommunicationTypes::~QLinkCommunicationTypes()
{
    qDebug() << "QLinkCommunicationTypes destroyed";
}

// TODO: 实现类方法
