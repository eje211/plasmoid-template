//
// Created by eeytan on 2026-03-31.
//

#ifndef HELLO_WORLD_PLASMOID_GLUCOSEREADING_H
#define HELLO_WORLD_PLASMOID_GLUCOSEREADING_H
#include <qdatetime.h>

#include <utility>

#include "Constants.h"

struct GlucoseReading: public QObject
{
    Q_OBJECT
public:
    GlucoseReading();

    GlucoseReading(const int mg, QString trend) :
        mg(mg),
        trend(std::move(trend)) {}

    GlucoseReading(const int mg, QString trend, QString const &timestamp) :
        mg(mg),
        trend(std::move(trend)),
        timestamp(QDateTime::fromString(timestamp)) {}

    QDateTime timestamp;

    int mg = -1;
    [[nodiscard]]
    int mmol() const {
        return static_cast<int>(mg / MG_TO_MMOL_RATIO);
    }
    QString trend;
    [[nodiscard]]
    QString trendSymbol() const {
        return DexcomTrendDirections[trend];
    };
};

#endif //HELLO_WORLD_PLASMOID_GLUCOSEREADING_H
