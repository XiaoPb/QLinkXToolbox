#include "QLinkRomaProtocol.h"
#include <QDebug>

QLinkRomaProtocol::QLinkRomaProtocol(QObject* parent)
    : QLinkProtocolsInterface(parent){
    qDebug() << "QLinkRomaProtocol created";
}

QLinkRomaProtocol::~QLinkRomaProtocol()
{
    qDebug() << "QLinkRomaProtocol destroyed";
}

// TODO: 实现类方法
