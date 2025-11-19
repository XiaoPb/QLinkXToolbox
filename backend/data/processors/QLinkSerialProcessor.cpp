#include "QLinkSerialProcessor.h"
#include <QDebug>

QLinkSerialProcessor::QLinkSerialProcessor(QObject* parent)
    : QObject(parent){
    qDebug() << "QLinkSerialProcessor created";
}

QLinkSerialProcessor::~QLinkSerialProcessor()
{
    qDebug() << "QLinkSerialProcessor destroyed";
}

// TODO: 实现类方法
