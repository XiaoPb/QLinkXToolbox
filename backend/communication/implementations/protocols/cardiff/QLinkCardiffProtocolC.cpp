#include "QLinkCardiffProtocolC.h"
#include <QDebug>

QLinkCardiffProtocolC::QLinkCardiffProtocolC(QObject* parent)
    : QLinkProtocolsInterface(parent){
    qDebug() << "QLinkCardiffProtocolC created";
}

QLinkCardiffProtocolC::~QLinkCardiffProtocolC()
{
    qDebug() << "QLinkCardiffProtocolC destroyed";
}

// TODO: 实现类方法
