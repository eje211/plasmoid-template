pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.dexcommonitor 1.0
import org.kde.kirigami as Kirigami

MouseArea {
    id: main
    objectName: "MonitorFullInterface"

    DexcomMonitor {
        id: monitor
    }

    Item {
        id: contentItem
        anchors.verticalCenter: main.verticalCenter
        anchors.fill: parent
        ColumnLayout {
            anchors.fill: parent
            RowLayout {
                ColumnLayout {
                    id: glucose
                    Label {
                        color: "white"
                        font.pixelSize: 22
                        anchors.centerIn: parent
                        text: monitor.reading ? monitor.reading : "Loading..."
                    }
                }
                ColumnLayout {
                    id: trend
                }
            }
            RowLayout {
                Label {
                    text: "down"
                }

            }
            RowLayout {
               // Rectangle {
               //     anchors.fill: plasmoid
               //      width: 200
               //      height: 200
               //      color: "#f00"
               //  }

            }
        }
    }
}