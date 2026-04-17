//
// Created by eeytan on 2026-04-09.
//
#include <QJsonObject>
#include <QJsonValue>

#include "GlucoseReading.h"
#include "Constants.h"

QDateTime GlucoseReading::string2DateTime(QString const &rawEpoch) {
    auto epoch = QString(rawEpoch);
    epoch.remove("Date(").remove(QString(")"));
    auto dateAndTZ = epoch.split(QLatin1Char('-'));
    const long millis = dateAndTZ[0].toLong();
    return QDateTime::fromMSecsSinceEpoch(millis);

}

GlucoseReading* GlucoseReading::fromJson(const QJsonValue &json) {
    QJsonObject object = json.toObject();
    const QString rawDateTime = object[JsonKeys[JSON_KEYS::DATE_TIME]].toString();
    return new GlucoseReading(
        object[JsonKeys[JSON_KEYS::VALUE]].toInt(),
        object[JsonKeys[JSON_KEYS::TREND]].toString(),
        rawDateTime);

}

int GlucoseReading::value() const {
    return value_;
}
QString GlucoseReading::trend() const {
    return trend_;
}
QDateTime GlucoseReading::timestamp() const {
    return timestamp_;
}