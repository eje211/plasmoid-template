#include "helloworldprovider.h"

HelloWorldProvider::HelloWorldProvider(QObject *parent)
    : QObject(parent) {}

QString HelloWorldProvider::message()
{
    return QStringLiteral("Hello World!");
}

QString HelloWorldProvider::NewReading() {
    return QStringLiteral("Hello World!");
}

void HelloWorldProvider::UpdateReading() {

}