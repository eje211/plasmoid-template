#pragma once
#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

class HelloWorldProvider : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString message READ message CONSTANT)
    Q_PROPERTY(QString NewReading READ NewReading NOTIFY ReadingChanged)

public:
    explicit HelloWorldProvider(QObject *parent = nullptr);
    [[nodiscard]] static QString message() ;
    [[nodiscard]] static QString NewReading();

private slots:
    static void UpdateReading();

signals:
    void ReadingChanged();
};
