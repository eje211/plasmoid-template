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
    property string cfg_usernameDefault: ""
    property int cfg_unit:  0
    property int cfg_unitDefault:  0
    property alias cfg_waitTime: waitTimeField.text
    property int cfg_waitTimeDefault: 5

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
            console.log("username from config:", Plasmoid.configuration.username)
            console.log("cfg_username value:", cfg_username)
            console.log("usernameField.text:", usernameField.text)
            passwordField.text = SettingsManager.password
        }

        TextField {
            id: waitTimeField
            Kirigami.FormData.label: "Minutes between polling:"
            validator: IntValidator {
                bottom: 1
                top: 20
            }
        }

        Item {
            height: 10 * Kirigami.Units.gridUnits
        }

        ColumnLayout {
            Kirigami.FormData.label: "Unit:"

            PlasmaComponents.RadioButton {
                text: "mg/dL"
                checked: cfg_unit === 0
                onToggled: if (checked) cfg_unit = 0
            }
            PlasmaComponents.RadioButton {
                text: "mmol/L"
                checked: cfg_unit === 1
                onToggled: if (checked) cfg_unit = 1
            }
        }
    }

}