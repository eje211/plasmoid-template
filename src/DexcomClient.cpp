#include "DexcomClient.h"
#include <QNetworkReply>
#include <QDebug>
#include <QTimer>

DexcomClient::DexcomClient(
    const DexcomIdentity& dexcom_identity, const LOCATION location) :
        dexcomIdentity_(dexcom_identity),
        location(location)
    {}

void DexcomClient::GetAccountId()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location] + DexcomPaths[ACCOUNT_ID_FROM_NAME_PATH];
    request.setUrl(path);
    const QByteArray data = dexcomIdentity_.toGetAccountId().toJson();

    QNetworkReply *reply =  manager->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetAccountId);
};

void DexcomClient::GetSessionId()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location] + DexcomPaths[SESSION_FROM_ACCOUNT_ID_PATH];
    request.setUrl(path);
    const QByteArray data = dexcomIdentity_.toGetSessionId().toJson();

    const QNetworkReply *reply =  manager->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetSessionId);
};

void DexcomClient::GetGlucoseReading()
{
    QNetworkRequest request;
    const QUrl path = DexcomServers[location] + DexcomPaths[GET_GLUCOSE_READING_PATH];
    request.setUrl(path);
    const QByteArray data = dexcomIdentity_.toGlucoseReading().toJson();

    QNetworkReply *reply =  manager->post(request, data);

    connect(reply, &QNetworkReply::errorOccurred, this, &DexcomClient::replyError);
    connect(reply, &QNetworkReply::finished, this, &DexcomClient::SetSessionId);
}

void DexcomClient::SetAccountId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << ("Error while reading reply");
    }
    dexcomIdentity_.accountId = QUuid(QString(data));
}

void DexcomClient::SetSessionId() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << ("Error while reading reply");
    }
    dexcomIdentity_.sessionId = QUuid(QString(data));
}

void DexcomClient::SetGlucoseReading() {
    auto *reply = qobject_cast<QNetworkReply *>(sender());
    auto data = reply->readAll();
    if (reply->error() != QNetworkReply::NoError) {
        qDebug() << ("Error while reading reply");
    }
    QJsonDocument json = QJsonDocument::fromJson (data);
    glucoseReading_ = new GlucoseReading(
        json["Value"].toInt(),
        json["Trend"].toString(),
        json["DT"].toString());

}

void DexcomClient::StartTimer() {
    // auto timer = new QTimer(this);
    // connect(timer, &QTimer::timeout, this, QOverload<>::of(&AnalogClock::update));
    // timer->start(1000);
}

void DexcomClient::NewReading() {

}

void DexcomClient::replyError(QNetworkReply::NetworkError code) {
}