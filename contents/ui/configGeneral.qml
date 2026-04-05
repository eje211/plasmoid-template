import QtQuick
import QtQuick.Controls as Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami
import org.kde.kcmutils as KCM
import org.kde.plasma.dexcommonitor 1.0

KCM.SimpleKCM {
    property alias cfg_username: usernameField.text

    Kirigami.FormLayout {
        anchors.left: parent.left
        anchors.right: parent.right
        Controls.TextField {
            id: usernameField
            Kirigami.FormData.label: "Username:"
            text: SettingsManager.username
        }

        Controls.TextField {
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
    }
}