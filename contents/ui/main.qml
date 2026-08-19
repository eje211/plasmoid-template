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

    DexcomMonitor {
        id: monitor
    }

    /**
     *
     */
    function startMonitor() {
        monitor.start(Plasmoid.configuration.username, SettingsManager.password)
        // monitor.start("eje211@gmail.com", SettingsManager.password)
    }

    /**
     *
     */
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

    fullRepresentation: Loader {
        Layout.minimumWidth: Kirigami.Units.gridUnit * 20
        Layout.minimumHeight: Kirigami.Units.gridUnit * 15
        Layout.preferredWidth: Kirigami.Units.gridUnit * 20
        Layout.preferredHeight: Kirigami.Units.gridUnit * 15

        source: {
            if (monitor.graphData.length === 0 && monitor.error === "")
                return "Waiting.qml"
            if (monitor.error !== "")
                return "Error.qml"
            return "MonitorDisplay.qml"
        }

        onLoaded: {
            console.log("Loader loaded:", source)
            if (source.toString().includes("MonitorDisplay")) {
                item.error = Qt.binding(() => monitor.error)
                item.trend = Qt.binding(() => monitor.trend)
                item.graphData = Qt.binding(() => monitor.graphData)
                item.unit = Qt.binding(() => Plasmoid.configuration.unit)
            }
        }
    }

    // function onGraphDataChanged() {
    //     console.log("monitor.graphData changed, length:", monitor.graphData.length)
    // }
}
