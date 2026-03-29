#pragma once
#include <QObject>
#include <QString>

class HelloWorldProvider : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString message READ message CONSTANT)

public:
    explicit HelloWorldProvider(QObject *parent = nullptr);
    QString message() const;
};
