#include "QLinkCommunicationRegistry.h"
#include <QDebug>

QLinkCommunicationRegistry::QLinkCommunicationRegistry(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkCommunicationRegistry created";
}

QLinkCommunicationRegistry::~QLinkCommunicationRegistry()
{
    qDebug() << "QLinkCommunicationRegistry destroyed";
}

// TODO: 实现类方法
