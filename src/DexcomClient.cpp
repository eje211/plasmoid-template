#include <algorithm>
#include <iterator>
#include "DexcomClient.h"
#include <QNetworkReply>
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
    qDebug() << "path: " << path;
    request.setUrl(path);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    const QByteArray data = dexcomIdentity_.toGetAccountId().toJson();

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
    qDebug() << "JSON data: " << data;

    QNetworkReply *reply =  manager_->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetSessionId);
}

void DexcomClient::GetGlucoseReading() {
    QNetworkRequest request;
    const QUrl path = DexcomServers[location_] + DexcomPaths[GET_GLUCOSE_READING_PATH];
    request.setUrl(path);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    const QByteArray data = dexcomIdentity_.toGlucoseReading().toJson();

    qDebug() << "Glucose reading data: " << data;

    const QNetworkReply *reply =  manager_->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetGlucoseReading );
}

void DexcomClient::SetAccountId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    qDebug() << "set account data: " << data;
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        emit fetchError("Auth failed: " + QString(data));
        return;
    }
    QString uuidStr = QString(data).remove('"');
    dexcomIdentity_.accountId = QUuid(QString(uuidStr));
    if (dexcomIdentity_.accountId.isNull()) {
        emit fetchError("Invalid account ID received");
        return;
    }
    GetSessionId();
}

void DexcomClient::SetSessionId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    const auto data = reply->readAll();
    qDebug() << "set session id: " << data;
    reply->deleteLater();
    if (reply->error() != QNetworkReply::NoError) {
        emit fetchError("Auth failed: " + QString(data));
        return;
    }
    const QString sessionId = QString(data).remove('"');
    dexcomIdentity_.sessionId = QUuid(sessionId);
    GetGlucoseReading();
}

void DexcomClient::replyError(QNetworkReply::NetworkError code) {
    emit fetchError("Network error: " + QString::number(code));

}

void DexcomClient::SetGlucoseReading() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    if (reply->error() != QNetworkReply::NoError) {
        reply->deleteLater();
        return;
    }

    auto data = reply->readAll();
    qDebug() << "Glucose reading respons: " << data;
    QJsonDocument json = QJsonDocument::fromJson (data);
    QJsonArray readings = json.array();
    if (readings.isEmpty()) {
        emit fetchError("No glucose data returned");
        return;
    }
    QList<GlucoseReading*> graphData;

    std::transform(readings.cbegin(), readings.cend(),
                    std::front_inserter(graphData),
                    [](const QJsonValue& currentReading) {
                        return GlucoseReading::fromJson(currentReading);
                    });
    emit glucoseReadingReady(graphData);
    reply->deleteLater();
}
