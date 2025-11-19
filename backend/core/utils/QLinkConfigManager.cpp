#include "QLinkConfigManager.h"
#include <QDebug>

QLinkConfigManager::QLinkConfigManager(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkConfigManager created";
}

QLinkConfigManager::~QLinkConfigManager()
{
    qDebug() << "QLinkConfigManager destroyed";
}

// TODO: 实现类方法
