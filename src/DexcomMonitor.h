#pragma once
#include <QTimer>
#include <QtQml/qqmlregistration.h>
#include "DexcomClient.h"
#include "GlucoseReading.h"


/*!
 * The root class of this plasmoid.
 */
class DexcomMonitor : public QObject
{
    // Qt boilerplate
    Q_OBJECT
    QML_ELEMENT

    // Objects that will be made available to the QML.
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)
    Q_PROPERTY(QString trend READ trend NOTIFY trendChanged)
    Q_PROPERTY(QList<GlucoseReading*> graphData READ graphData NOTIFY graphDataChanged)

public:
    explicit DexcomMonitor(QObject *parent = nullptr);

    [[nodiscard]] QString error() const;
    [[nodiscard]] QString trend() const;
    [[nodiscard]] QList<GlucoseReading*> graphData() const;

    //! Method callable from QML.
    Q_INVOKABLE void start(const QString &username, const QString &password);

signals:
    //! An error has occurred.
    void errorChanged();
    //! The data has changed.
    void graphDataChanged();
    //! The trend arrow has cĥanged.
    void trendChanged();

private slots:
    void onGlucoseReadingReady(
        const QList<GlucoseReading*>& graphData);
    void onFetchError(const QString &message);

private:
    DexcomClient *client_ = nullptr;
    QTimer *timer_ = nullptr;
    QString error_;
    // bool mg_dl_ = true;
    QString trend_;
    QList<GlucoseReading*> graphData_ = {};
};
