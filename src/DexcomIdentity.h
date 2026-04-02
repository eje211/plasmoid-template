//
// Created by eeytan on 2026-03-31.
//

#ifndef HELLO_WORLD_PLASMOID_DEXCOMIDENTITY_H
#define HELLO_WORLD_PLASMOID_DEXCOMIDENTITY_H
#include <qjsonobject.h>
#include <QString>


struct DexcomIdentity {
    QString username;
    QString password;
    QUuid accountId = QUuid();
    QUuid sessionId = QUuid();

    DexcomIdentity(const QString& username, const QString& password);
    DexcomIdentity(const QString& username, const QString& password, const QUuid& sessionId);

    [[nodiscard]]
    QJsonDocument toGetAccountId() const;
    [[nodiscard]]
    QJsonDocument toGetSessionId() const;
    [[nodiscard]]
    QJsonDocument toGlucoseReading() const;
};



#endif //HELLO_WORLD_PLASMOID_DEXCOMIDENTITY_H
