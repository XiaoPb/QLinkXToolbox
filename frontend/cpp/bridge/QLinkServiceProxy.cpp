

#include "QLinkServiceProxy.h"
#include <QDebug>

QLinkServiceProxy::QLinkServiceProxy(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkServiceProxy created";
}

QLinkServiceProxy::~QLinkServiceProxy()
{
    qDebug() << "QLinkServiceProxy destroyed";
}

// TODO: 实现类方法
