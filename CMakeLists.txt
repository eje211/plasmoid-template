cmake_minimum_required(VERSION 3.16)
project(hello-world-plasmoid)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(ECM REQUIRED NO_MODULE)
set(CMAKE_MODULE_PATH ${ECM_MODULE_PATH})

# Set KDE install dir variables before Qt6 or Plasma pull in KDEInstallDirs,
# to suppress the "got its value from CMAKE_INSTALL_*" warnings.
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

find_package(Qt6 REQUIRED COMPONENTS Core Qml)
find_package(KF6 REQUIRED COMPONENTS Config)
find_package(Plasma REQUIRED)

add_library(helloworld_plugin SHARED
    src/plugin.cpp
    src/helloworldprovider.cpp
)

target_link_libraries(helloworld_plugin
    Qt6::Core
    Qt6::Qml
)

install(TARGETS helloworld_plugin
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/helloworld)

install(FILES qmldir
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/helloworld)

install(DIRECTORY ${CMAKE_SOURCE_DIR}/
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.helloworld
    FILES_MATCHING
    PATTERN "contents/*"
    PATTERN "metadata.json"
)

install(TARGETS helloworld_plugin
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/helloworld)

install(FILES qmldir
    DESTINATION ${CMAKE_INSTALL_PREFIX}/lib/qml/org/kde/plasma/helloworld)

install(FILES metadata.json
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.helloworld)

install(FILES contents/ui/main.qml
    DESTINATION ${CMAKE_INSTALL_PREFIX}/share/plasma/plasmoids/org.kde.plasma.helloworld/contents/ui)
