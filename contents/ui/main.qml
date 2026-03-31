import QtQuick
import org.kde.plasma.plasmoid
import org.kde.plasma.components as PlasmaComponents
import org.kde.plasma.workspace.dbus as DBus

PlasmoidItem {
    id: root
    preferredRepresentation: fullRepresentation

    property string message: "Loading..."

//     Component.onCompleted: {
//         const reply = DBus.SessionBus.asyncCall(new DBus.dbusMessage({
//             service: "org.kde.plasma.helloworld",
//             path: "/org/kde/plasma/helloworld",
//             iface: "org.kde.plasma.helloworld",
//             member: "GetMessage"
// 
//         }))
//         reply.finished.connect(() => {
//             if (!reply.isError) {
//                 root.message = reply.value
//             } else {
//                 root.message = "DBus error: " + reply.error.message
//             }
//         })
//     }
Component.onCompleted: {
    const msg = {
        "service": "org.kde.plasma.helloworld",
        "path": "/org/kde/plasma/helloworld",
        "iface": "org.kde.plasma.helloworld",
        "member": "GetMessage"
    }
    const reply = DBus.SessionBus.asyncCall(msg)
    reply.finished.connect(() => {
        if (!reply.isError) {
            root.message = reply.value
        } else {
            root.message = "DBus error: " + reply.error.message
        }
    })
}

    fullRepresentation: PlasmaComponents.Label {
        text: root.message
    }
}
