cmake_minimum_required(VERSION 3.16)
project(dexcom-monitor-plasmoid)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

set(KDE_INSTALL_BINDIR      ${CMAKE_INSTALL_PREFIX}/bin)
set(KDE_INSTALL_SBINDIR     ${CMAKE_INSTALL_PREFIX}/sbin)
set(KDE_INSTALL_LIBDIR      ${CMAKE_INSTALL_PREFIX}/lib)
set(KDE_INSTALL_LIBEXECDIR  ${CMAKE_INSTALL_PREFIX}/lib/libexec)
set(KDE_INSTALL_INCLUDEDIR  ${CMAKE_INSTALL_PREFIX}/include)
set(KDE_INSTALL_LOCALSTATEDIR ${CMAKE_INSTALL_PREFIX}/var)
set(KDE_INSTALL_SHAREDSTATEDIR ${CMAKE_INSTALL_PREFIX}/com)
set(KDE_INSTALL_DATAROOTDIR ${CMAKE_INSTALL_PREFIX}/share)
set(KDE_INSTALL_DATADIR     ${CMAKE_INSTALL_PREFIX}/share)
set(KDE_INSTALL_LOCALEDIR   ${CMAKE_INSTALL_PREFIX}/share/locale)
set(KDE_INSTALL_MANDIR      ${CMAKE_INSTALL_PREFIX}/share/man)
set(KDE_INSTALL_INFODIR     ${CMAKE_INSTALL_PREFIX}/share/info)
set(KDE_INSTALL_SYSCONFDIR  ${CMAKE_INSTALL_PREFIX}/etc)

find_package(Qt6 REQUIRED COMPONENTS Core Qml Quick)
find_package(KF6 REQUIRED COMPONENTS Config CoreAddons WidgetsAddons)
find_package(KF6Config REQUIRED)
find_package(Plasma REQUIRED)
find_package(Qt6Keychain REQUIRED)

qt_policy(SET QTP0001 OLD)

set(CMAKE_INSTALL_RPATH "${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/dexcommonitor")
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)

qt_add_qml_module(dexcommonitor_plugin
        URI org.kde.plasma.dexcommonitor
        VERSION 1.0
        OUTPUT_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/org/kde/plasma/dexcommonitor
        SOURCES
            src/Constants.h
            src/DexcomClient.cpp
            src/DexcomClient.h
            src/DexcomIdentity.cpp
            src/DexcomIdentity.h
            src/GlucoseReading.h
            src/DexcomMonitor.cpp
            src/DexcomMonitor.h
            src/SettingsManager.cpp
            src/SettingsManager.h
)

target_link_libraries(dexcommonitor_plugin PRIVATE
    Qt6::Core
    Qt6::Qml
    Qt6::Network
    KF6::ConfigCore
    KF6::WidgetsAddons
    qt6keychain
)

target_include_directories(dexcommonitor_plugin PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

install(TARGETS dexcommonitor_plugin dexcommonitor_pluginplugin
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/dexcommonitor)

install(FILES
        ${CMAKE_CURRENT_BINARY_DIR}/org/kde/plasma/dexcommonitor/qmldir
        ${CMAKE_CURRENT_BINARY_DIR}/org/kde/plasma/dexcommonitor/dexcommonitor_plugin.qmltypes
        DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/dexcommonitor)

install(FILES metadata.json
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.dexcommonitor)

install(FILES contents/ui/main.qml contents/ui/configGeneral.qml contents/ui/MonitorDisplay.qml
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.dexcommonitor/contents/ui)

install(CODE "
    file(READ \"\${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/dexcommonitor/qmldir\" QMLDIR_CONTENTS)
    string(REGEX REPLACE \"prefer [^\n]*\n\" \"\" QMLDIR_CONTENTS \"\${QMLDIR_CONTENTS}\")
    file(WRITE \"\${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/dexcommonitor/qmldir\" \"\${QMLDIR_CONTENTS}\")
")

# ADD THIS new install rule:
install(FILES contents/config/config.qml
        DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.dexcommonitor/contents/config)

install(FILES contents/config/main.xml
        DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.dexcommonitor/contents/config)
