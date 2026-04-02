#pragma once
#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

class HelloWorldProvider : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    Q_PROPERTY(QString message READ message CONSTANT)

public:
    explicit HelloWorldProvider(QObject *parent = nullptr);
    [[nodiscard]] static QString message() ;
    [[nodiscard]] static QString fact();
};
