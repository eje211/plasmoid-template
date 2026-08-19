pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents
import org.kde.kirigami as Kirigami

GridLayout {
    id: error
    objectName: "ErrorFrame"

    RowLayout {
        ColumnLayout {
            Rectangle {
                color: Kirigami.Theme.negativeTextColor
                radius: 60
                Rectangle {
                    color: Kirigami.Theme.backgroundColor
                    Label {
                        color: Kirigami.Theme.textColor
                        text: "Something went wrong."
                    }
                }
            }
        }
    }
}