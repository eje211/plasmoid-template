//
// Created by eeytan on 2026-03-31.
//

#ifndef HELLO_WORLD_PLASMOID_DEXCOM_IDENTITY_H
#define HELLO_WORLD_PLASMOID_DEXCOM_IDENTITY_H
#include <qjsonobject.h>
#include <QString>

/*!
 * A representation of the user's identity for use with the
 * Dexcom API.
 */
struct DexcomIdentity {
    //! The user's Dexcom login.
    QString username;
    //! The user's Dexcom password.
    QString password;
    //! The user's account ID, once it is known.
    QUuid accountId = QUuid();
    //! The current session ID, once it is known.
    QUuid sessionId = QUuid();

    //! Constructor for only the username and password are known.
    DexcomIdentity(QString  username, QString  password);
    //! Constructor for when the username, password, and session ID are known.
    DexcomIdentity(QString  username, QString  password, const QUuid& sessionId);

    //! The JSON data needed to get the account ID from the username and password.
    [[nodiscard]]
    QJsonDocument toGetAccountId() const;
    //! The JSON data needed to get a session ID from the account ID.
    [[nodiscard]]
    QJsonDocument toGetSessionId() const;
    //! The JSON needed to get graph data using the current session ID.
    [[nodiscard]]
    QJsonDocument toGlucoseReading() const;
};



#endif //HELLO_WORLD_PLASMOID_DEXCOM_IDENTITY_H
