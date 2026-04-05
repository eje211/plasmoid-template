#pragma once
#include <QObject>
#include <QString>
#include <QTimer>
#include <QtQml/qqmlregistration.h>
#include "DexcomClient.h"
#include "GlucoseReading.h"

class DexcomMonitor : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString reading READ reading NOTIFY readingChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

public:
    explicit DexcomMonitor(QObject *parent = nullptr);

    [[nodiscard]] QString reading() const;
    [[nodiscard]] QString error() const;

    Q_INVOKABLE void start(const QString &username, const QString &password);

signals:
    void readingChanged();
    void errorChanged();

private slots:
    void onGlucoseReadingReady(const GlucoseReading& glucoseReading);
    void onFetchError(const QString &message);

private:
    DexcomClient *client_ = nullptr;
    QTimer *timer_ = nullptr;
    QString reading_;
    QString error_;
};
