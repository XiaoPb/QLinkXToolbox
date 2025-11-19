#pragma once

#ifndef QLINKDATAMODEL_H
#define QLINKDATAMODEL_H

#include <QObject>
#include <QByteArray>
#include <QString>
#include <QDateTime>

/**
 * @brief 数据模型类，用于表示单个数据项
 * 
 * 包含数据的时间戳、源标识、原始数据和大小等信息
 */
struct QLinkDataModel
{
    QDateTime timestamp;    ///< 数据时间戳
    QString sourceId;       ///< 数据源标识
    QByteArray data;        ///< 原始数据
    int size;               ///< 数据大小（字节）
    
    QLinkDataModel() : size(0) {}
    
    QLinkDataModel(const QDateTime& ts, const QString& src, const QByteArray& d) 
        : timestamp(ts), sourceId(src), data(d), size(d.size()) {}
    
    bool isValid() const {
        return !data.isEmpty() && size > 0;
    }
    
    bool operator==(const QLinkDataModel& other) const {
        return timestamp == other.timestamp &&
               sourceId == other.sourceId &&
               data == other.data &&
               size == other.size;
    }
};

#endif // QLINKDATAMODEL_H