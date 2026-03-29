#include "helloworldprovider.h"

HelloWorldProvider::HelloWorldProvider(QObject *parent)
    : QObject(parent) {}

QString HelloWorldProvider::message() const
{
    return QStringLiteral("Hello World!");
}
