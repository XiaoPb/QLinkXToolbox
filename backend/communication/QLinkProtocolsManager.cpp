#include "QLinkProtocolsManager.h"
#include <QDebug>

QLinkProtocolsManager::QLinkProtocolsManager(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkProtocolsManager created";
}

QLinkProtocolsManager::~QLinkProtocolsManager()
{
    qDebug() << "QLinkProtocolsManager destroyed";
}

// TODO: 实现类方法
