import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.plasma.components as PlasmaComponents
import org.kde.kirigamiaddons.formcard as FormCard
import org.kde.plasma.plasmoid
import org.kde.plasma.dexcommonitor 1.0

KCM.SimpleKCM {
    property alias cfg_username: usernameField.text
    property alias cfg_unit:  unitButton.currentIndex

    Kirigami.FormLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        TextField {
            id: usernameField
            Kirigami.FormData.label: "Username:"
        }

        TextField {
            id: passwordField
            Kirigami.FormData.label: "Password:"
            echoMode: TextInput.Password
            text: SettingsManager.password
            onEditingFinished: SettingsManager.savePassword(text)
        }

        Connections {
            target: SettingsManager
            function onPasswordChanged() {
                passwordField.text = SettingsManager.password
            }
        }

        Component.onCompleted: {
            passwordField.text = SettingsManager.password
            cfg_unit = SettingsManager.unit
        }
        Item {
            height: 10 * Kirigami.Units.gridUnits
        }
        ColumnLayout: FormCard.FormCard {
            FormCard.FormButtonDelegate {
                id: unitButton
                model: [
                    "mg/dl",
                    "mmol/l"
                ]
                onCurrentIndexChanged: {
                    cfg_unit = currentIndex
                }
                Component.onCompleted: {
                    currentIndex = Plasmmoid.configuration.unit
                }
                text: "Readings unit"
            }
        }
    }

}