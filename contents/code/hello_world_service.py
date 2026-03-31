#!/usr/bin/env python3

from dasbus.connection import SessionMessageBus
from dasbus.server.interface import dbus_interface
from dasbus.typing import Str
from gi.repository import GLib

@dbus_interface("org.kde.plasma.helloworld")
class HelloWorldInterface:
    def GetMessage(self) -> Str:
        return "Hello, World!"

def main():
    bus = SessionMessageBus()
    bus.publish_object("/org/kde/plasma/helloworld", HelloWorldInterface())
    bus.register_service("org.kde.plasma.helloworld")
    loop = GLib.MainLoop()
    loop.run()

if __name__ == '__main__':
    main()
