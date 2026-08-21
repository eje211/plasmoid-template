import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.plasmoid
import org.kde.plasma.dexcommonitor 1.0

KCM.SimpleKCM {
    property alias cfg_username: usernameField.text
    property int cfg_unit:  0
    property int cfg_unitDefault:  0

    Component.onCompleted: {
        console.log("On completed.")
        console.log("username from config:", Plasmoid.configuration.username)
        console.log("cfg_username value:", cfg_username)
        console.log("usernameField.text:", usernameField.text)
        passwordField.text = SettingsManager.password
    }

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