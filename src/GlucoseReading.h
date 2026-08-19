//
// Created by eeytan on 2026-03-31.
//

#ifndef HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
#define HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
#include <qdatetime.h>
#include <QtQml/qqmlregistration.h>

#include <utility>

#include "Constants.h"


/*!
 * A representation of a single glucose reading from the device, as provided
 * by the server.
 */
struct GlucoseReading: public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(int value READ value NOTIFY valueChanged)
    Q_PROPERTY(QString trend READ trend NOTIFY trendChanged)
    Q_PROPERTY(QDateTime timestamp READ timestamp NOTIFY timestampChanged)

public:
    //! The glucose value in mg/dL.
    [[nodiscard]] int value() const;
    //! The current trend, as a descriptive string.
    [[nodiscard]] QString trend() const;
    //! The timestamp associated with that specific reading.
    [[nodiscard]] QDateTime timestamp() const;

    GlucoseReading() = default;

    //! Constructor for when the value and trend are known.
    GlucoseReading(const int value, QString trend) :
        value_(value),
        trend_(std::move(trend)) {}

    //! Constructor for when the value, trend, and timestamp are known.
    GlucoseReading(const int value, QString trend, QString const &timestamp) :
        value_(value),
        trend_(std::move(trend)),
        timestamp_(string2DateTime(timestamp)) {}

    //! Constructs the Qt object for existing JSON data.
    static GlucoseReading* fromJson(const QJsonValue &json);

    [[nodiscard]]
    int mmol() const {
        return static_cast<int>(value_ / MG_TO_MMOL_RATIO);
    }
    [[nodiscard]]
    QString trendSymbol() const {
        return DexcomTrendDirections[trend_];
    }

    //! Formats the date from the way it's returned by the Dexcom API to a
    //! dynamically formatted object.
    static QDateTime string2DateTime(QString const &rawEpoch);

signals:

    void trendChanged();
    void valueChanged();
    void timestampChanged();

private:
    //! The current reading value. -1 means not set yet.
    int value_ = -1;
    //! The current trend.
    QString trend_;
    /// The timestamp for this value.
    QDateTime timestamp_;
};
#endif //HELLO_WORLD_PLASMOID_GLUCOSE_READING_H
