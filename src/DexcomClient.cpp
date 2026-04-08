#include "DexcomClient.h"
#include <QNetworkReply>
#include <QDebug>
#include <QJsonArray>
#include <qqmlprivate.h>


DexcomClient::DexcomClient(
    const DexcomIdentity& dexcom_identity, const LOCATION location) :
        dexcomIdentity_(dexcom_identity),
        location_(location) {}

void DexcomClient::fetchAll() {
    GetAccountId();
}


void DexcomClient::GetAccountId()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location_] + DexcomPaths[ACCOUNT_ID_FROM_NAME_PATH];
    request.setUrl(path);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    const QByteArray data = dexcomIdentity_.toGetAccountId().toJson();
    qDebug() << "GetAccountId request body:" << data;

    QNetworkReply *reply =  manager_->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetAccountId);
}

void DexcomClient::GetSessionId()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location_] + DexcomPaths[SESSION_FROM_ACCOUNT_ID_PATH];
    request.setUrl(path);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    const QByteArray data = dexcomIdentity_.toGetSessionId().toJson();

    QNetworkReply *reply =  manager_->post(request, data);
    qDebug() << "GetSessionId request body:" << data;

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetSessionId);
}

void DexcomClient::GetGlucoseReading()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location_] + DexcomPaths[GET_GLUCOSE_READING_PATH];
    request.setUrl(path);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    const QByteArray data = dexcomIdentity_.toGlucoseReading().toJson();

    QNetworkReply *reply =  manager_->get(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetGlucoseReading );
}

void DexcomClient::SetAccountId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "SetAccountId error:" << data;
        emit fetchError("Auth failed: " + QString(data));
        return;
    }
    qDebug() << "SetAccountId raw response:" << data;
    QString uuidStr = QString(data).remove('"');
    qDebug() << "Cleaned response" << uuidStr;
    dexcomIdentity_.accountId = QUuid(QString(uuidStr));
    qDebug() << "UUID identity" << dexcomIdentity_.accountId;
    if (dexcomIdentity_.accountId.isNull()) {
        qDebug() << "UUID identity response:" << dexcomIdentity_.accountId << " and " <<dexcomIdentity_.accountId.isNull();
        emit fetchError("Invalid account ID received");
        return;
    }
    qDebug() << "It's good";
    GetSessionId();
}

void DexcomClient::SetSessionId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << "SetAccountId error:" << data;
        emit fetchError("Auth failed: " + QString(data));
        return;
    }
    qDebug() << "SetAccountId raw response:" << data;
    QString sessionId = QString(data).remove('"');
    dexcomIdentity_.sessionId = QUuid(sessionId);
    GetGlucoseReading();
}

void DexcomClient::SetGlucoseReading() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << ("Error while reading reply");
        reply->deleteLater();
        return;
    }

    auto data = reply->readAll();
    QJsonDocument json = QJsonDocument::fromJson (data);
    QJsonArray array = json.array();
    if (array.isEmpty()) {
        emit fetchError("No glucose data returned");
        return;
    }
    QJsonObject obj = array.first().toObject();
    qDebug() << "Glucose data returned:" << obj;
    const auto reading = GlucoseReading(
        obj["Value"].toInt(),
        obj["Trend"].toString(),
        obj["DT"].toString());
    qDebug() << "Glucose reading:" << reading.mg << reading.trend << reading.timestamp;
    emit glucoseReadingReady(reading);
    reply->deleteLater();

}

void DexcomClient::replyError(QNetworkReply::NetworkError code) {
    emit fetchError("Network error: " + QString::number(code));

}