#include "QLinkBluetoothProcessor.h"
#include <QDebug>

QLinkBluetoothProcessor::QLinkBluetoothProcessor(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkBluetoothProcessor created";
}

QLinkBluetoothProcessor::~QLinkBluetoothProcessor()
{
    qDebug() << "QLinkBluetoothProcessor destroyed";
}

// TODO: 实现类方法
