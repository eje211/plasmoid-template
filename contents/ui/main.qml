import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.helloworld 1.0

PlasmoidItem {
    preferredRepresentation: fullRepresentation

    HelloWorldProvider {
        id: provider
    }

    fullRepresentation: PlasmaComponents.Label {
        text: provider.message
        font.pixelSize: 18
    }
}
