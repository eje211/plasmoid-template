import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.dexcommonitor 1.0

PlasmoidItem {
    preferredRepresentation: fullRepresentation

    DexcomMonitor {
        id: monitor
    }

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
    }

    fullRepresentation: PlasmaComponents.Label {
        text: monitor.error ? monitor.error : (monitor.reading ? monitor.reading : "Loading...")
        font.pixelSize: 18
    }
}
