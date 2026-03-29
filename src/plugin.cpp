#include "plugin.h"
#include "helloworldprovider.h"
#include <QtQml>

void HelloWorldPlugin::registerTypes(const char *uri)
{
    qmlRegisterType<HelloWorldProvider>(uri, 1, 0, "HelloWorldProvider");
}
