pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.components as PlasmaComponents
import org.kde.kirigami as Kirigami

GridLayout {
    RowLayout {
        ColumnLayout {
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