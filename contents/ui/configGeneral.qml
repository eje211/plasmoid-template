import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.dexcommonitor 1.0

KCM.SimpleKCM {
    function getUnit() {
        for (let i = 0; i < unitSelection.children.length; i++) {
            let child = unitSelection.children[i]
            if (!(child instanceof RadioButton)) {
                continue
            }
            if (child.checked === true) {
                return child.value
            }
        }
        return 0
    }

    property alias cfg_username: usernameField.text
    property string cfg_usernameDefault: "name@address.net"
    property alias cfg_unit: getUnit()
    property int unitDefault: 0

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
        }
        Item {
            height: 10 * Kirigami.Units.gridUnits
        }
        ColumnLayout {
            id: unitSelection
            Kirigami.FormData.label: "Unit"
            RowLayout {
                PlasmaComponents.RadioButton {
                    text: "mg/dl"
                    property int val: 0
                    checked: true
                    autoExclusive: true
                }
                PlasmaComponents.RadioButton {
                    text: "mmol/l"
                    property int val: 1
                    autoExclusive: true
                }
            }
        }
    }

}