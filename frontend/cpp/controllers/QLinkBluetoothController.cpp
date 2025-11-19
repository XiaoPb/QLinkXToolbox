#include "QLinkBluetoothController.h"
#include <QDebug>

QLinkBluetoothController::QLinkBluetoothController(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkBluetoothController created";
}

QLinkBluetoothController::~QLinkBluetoothController()
{
    qDebug() << "QLinkBluetoothController destroyed";
}

// TODO: 实现类方法
