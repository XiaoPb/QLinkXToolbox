#include "QLinkProtocolsInterface.h"
#include <QDebug>

QLinkProtocolsInterface::QLinkProtocolsInterface(QObject* parent)
    : QObject(parent)
{
    qDebug() << "QLinkProtocolsInterface created";
}

QLinkProtocolsInterface::~QLinkProtocolsInterface()
{
    qDebug() << "QLinkProtocolsInterface destroyed";
}