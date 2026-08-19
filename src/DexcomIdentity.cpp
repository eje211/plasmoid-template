//
// Created by eeytan on 2026-03-31.
//

#include "DexcomIdentity.h"

#include <utility>

#include "Constants.h"

DexcomIdentity::DexcomIdentity(QString  username, QString  password) :
    username(std::move(username)),
    password(std::move(password))
{}

DexcomIdentity::DexcomIdentity(QString  username, QString  password, const QUuid& sessionId):
    username(std::move(username)),
    password(std::move(password)),
    sessionId(sessionId)
{}

QJsonDocument DexcomIdentity::toGetAccountId() const {
    QJsonDocument jsonDocument;
    QJsonObject jsonObject;
    jsonObject.insert("accountName", "eje211@gmail.com"); // username);
    jsonObject.insert("password", "rU6cSRUiv-z!mU8");// password);
    jsonObject.insert("applicationId", APPLICATION_ID.toString(QUuid::WithoutBraces));
    jsonDocument.setObject(jsonObject);
    qDebug() << jsonDocument;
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
