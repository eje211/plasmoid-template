#pragma once
#include <QTimer>
#include <QtQml/qqmlregistration.h>
#include "DexcomClient.h"
#include "GlucoseReading.h"

class DexcomMonitor : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(QString unit READ unit NOTIFY unitChanged)
    Q_PROPERTY(QString trend READ trend NOTIFY trendChanged)
    Q_PROPERTY(QList<GlucoseReading*> graphData READ graphData NOTIFY graphDataChanged)

public:
    explicit DexcomMonitor(QObject *parent = nullptr);

    [[nodiscard]] QString error() const;
    [[nodiscard]] QString unit() const;
    [[nodiscard]] QString trend() const;
    [[nodiscard]] QList<GlucoseReading*> graphData() const;

    Q_INVOKABLE void start(const QString &username, const QString &password);

signals:
    void errorChanged();
    void unitChanged();
    void graphDataChanged();
    void trendChanged();

private slots:
    void onGlucoseReadingReady(
        const QList<GlucoseReading*>& graphData);
    void onFetchError(const QString &message);

private:
    DexcomClient *client_ = nullptr;
    QTimer *timer_ = nullptr;
    QString error_;
    bool mg_dl_ = true;
    QString trend_;;
    QList<GlucoseReading*> graphData_ = {};
};
