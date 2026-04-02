#include "DexcomMonitor.h"

HelloWorldProvider::HelloWorldProvider(QObject *parent)
    : QObject(parent) {}

QString HelloWorldProvider::message()
{
    return QStringLiteral("Hello World!");
}

QString HelloWorldProvider::fact() {
    return QStringLiteral("Hello World!");
}
