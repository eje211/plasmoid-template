import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as Core
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.dexcommonitor 1.0

PlasmoidItem {
    id: plasmoid
    preferredRepresentation: fullRepresentation
    anchors.fill: parents
    width: Kirigami.Units.gridUnit * 10
    height: Kirigami.Units.gridUnit * 4
    fullRepresentation: MonitorDisplay {}

    Component.onCompleted: {
        monitor.start("eje211@gmail.com", SettingsManager.password)
        // monitor.start(Plasmoid.configuration.username, SettingsManager.password)
    }

    Connections {
        target: SettingsManager

        function onPasswordChanged() {
            monitor.start("eje211@gmail.com", SettingsManager.password)
            //            monitor.start(Plasmoid.configuration.username, SettingsManager.password)
        }

        // fullRepresentation: PlasmaComponents.Label {
        //     text: monitor.error ? monitor.error : (monitor.reading ? monitor.reading : "Loading...")
        //     font.pixelSize: 18
        // }
    }
}
