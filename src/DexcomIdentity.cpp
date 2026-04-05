//
// Created by eeytan on 2026-03-31.
//

#include "DexcomIdentity.h"

#include "Constants.h"

DexcomIdentity::DexcomIdentity(const QString& username, const QString& password) :
    username(username),
    password(password)
{}

DexcomIdentity::DexcomIdentity(const QString& username, const QString& password, const QUuid& sessionId):
    username(username),
    password(password),
    sessionId(sessionId)
{}

QJsonDocument DexcomIdentity::toGetAccountId() const {
    QJsonDocument jsonDocument;
    QJsonObject jsonObject;
    jsonObject.insert("accountName", username);
    jsonObject.insert("password", password);
    jsonObject.insert("applicationId", APPLICATION_ID.toString(QUuid::WithoutBraces));
    jsonDocument.setObject(jsonObject);
    return jsonDocument;
}

QJsonDocument DexcomIdentity::toGetSessionId() const {
    QJsonDocument jsonDocument;
    QJsonObject jsonObject;
    jsonObject.insert("accountId", accountId.toString(QUuid::WithoutBraces));
    jsonObject.insert("password", password);
    jsonObject.insert("applicationId", APPLICATION_ID.toString(QUuid::WithoutBraces));
    jsonDocument.setObject(jsonObject);
    return jsonDocument;
}

QJsonDocument DexcomIdentity::toGlucoseReading() const {
    QJsonDocument jsonDocument;
    QJsonObject jsonObject;
    jsonObject.insert("sessionId", sessionId.toString(QUuid::WithoutBraces));
    jsonObject.insert("maxCount", MAX_COUNT);
    jsonObject.insert("minutes", MINUTES);
    jsonDocument.setObject(jsonObject);
    return jsonDocument;
}
