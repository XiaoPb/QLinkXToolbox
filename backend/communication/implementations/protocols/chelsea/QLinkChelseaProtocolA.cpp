#include "QLinkChelseaProtocolA.h"
#include <QDebug>

QLinkChelseaProtocolA::QLinkChelseaProtocolA(QObject* parent)
    : QLinkProtocolsInterface(parent){
    qDebug() << "QLinkChelseaProtocolA created";
}

QLinkChelseaProtocolA::~QLinkChelseaProtocolA()
{
    qDebug() << "QLinkChelseaProtocolA destroyed";
}

// TODO: 实现类方法
