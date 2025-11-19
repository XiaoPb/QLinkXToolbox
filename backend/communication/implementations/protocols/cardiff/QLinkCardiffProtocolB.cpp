#include "QLinkCardiffProtocolB.h"
#include <QDebug>

QLinkCardiffProtocolB::QLinkCardiffProtocolB(QObject* parent)
    : QLinkProtocolsInterface(parent){
    qDebug() << "QLinkCardiffProtocolB created";
}

QLinkCardiffProtocolB::~QLinkCardiffProtocolB()
{
    qDebug() << "QLinkCardiffProtocolB destroyed";
}

// TODO: 实现类方法
