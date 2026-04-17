//
// Created by eeytan on 2026-03-31.
//

#ifndef HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
#define HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
#include <qdatetime.h>
#include <QtQml/qqmlregistration.h>

#include <utility>

#include "Constants.h"

struct GlucoseReading: public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int value READ value NOTIFY valueChanged)
    Q_PROPERTY(QString trend READ trend NOTIFY trendChanged)
    Q_PROPERTY(QDateTime timestamp READ timestamp NOTIFY timestampChanged)

public:
    [[nodiscard]] int value() const;
    [[nodiscard]] QString trend() const;
    [[nodiscard]] QDateTime timestamp() const;

    GlucoseReading() = default;

    GlucoseReading(const int value, QString trend) :
        value_(value),
        trend_(std::move(trend)) {}

    GlucoseReading(const int value, QString trend, QString const &timestamp) :
        value_(value),
        trend_(std::move(trend)),
        timestamp_(string2DateTime(timestamp)) {}

    static GlucoseReading* fromJson(const QJsonValue &json);

    [[nodiscard]]
    int mmol() const {
        return static_cast<int>(value_ / MG_TO_MMOL_RATIO);
    }
    [[nodiscard]]
    QString trendSymbol() const {
        return DexcomTrendDirections[trend_];
    };

    static QDateTime string2DateTime(QString const &rawEpoch);

signals:

    void trendChanged();
    void valueChanged();
    void timestampChanged();

private:
    int value_ = -1;
    QString trend_;
    QDateTime timestamp_;
};
#endif //HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
