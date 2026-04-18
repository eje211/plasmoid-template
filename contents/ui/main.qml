import QtQuick
import QtQuick.Layouts
import QtQuick.Controls as Controls
import org.kde.kirigami as Kirigami
import org.kde.plasma.core as Core
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.dexcommonitor 1.0

PlasmoidItem {
    id: root
    preferredRepresentation: fullRepresentation
    anchors.fill: parent

    function startMonitor() {
        monitor.start(Plasmoid.configuration.username, SettingsManager.password)
        // monitor.start("eje211@gmail.com", SettingsManager.password)
    }

    Component.onCompleted: {
        startMonitor()
    }

    Connections {
        target: Plasmoid.configuration
        function onUsernameChanged() {
            startMonitor()
        }
    }

    Connections {
        target: SettingsManager
        function onPasswordChanged() {
            startMonitor()
        }
    }

    DexcomMonitor {
        id: monitor
    }

    fullRepresentation: MonitorDisplay {
        Layout.minimumWidth: Kirigami.Units.gridUnit * 20
        Layout.minimumHeight: Kirigami.Units.gridUnit * 15
        Layout.preferredWidth: Kirigami.Units.gridUnit * 20
        Layout.preferredHeight: Kirigami.Units.gridUnit * 15
        error: monitor.error
        trend: monitor.trend
        graphData: monitor.graphData
        unit: 0
    }
}
