/*
  Dexcom_follow.h - Library for following blood glucous levels of a dexcom sensor remotely.
  Created by Michael J. Hynes 1st August 2023.
  Released into the public domain.
*/

#ifndef HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
#define HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H

#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QObject>

#include "Constants.h"
#include "DexcomIdentity.h"
#include "GlucoseReading.h"

class DexcomClient: public QObject {
    Q_OBJECT
private:
    DexcomIdentity dexcomIdentity_;
    LOCATION location;
    const GlucoseReading  *glucoseReading_;
    QNetworkAccessManager *manager = new QNetworkAccessManager(this);
    void NewReading();

public:
    explicit DexcomClient(const DexcomIdentity& dexcom_identity, LOCATION location=US);
    [[nodiscard]]
    DexcomIdentity const& dexcomIdentity() const {
        return dexcomIdentity_;
    }
    void dexcomIdentity(DexcomIdentity const& dexcomIdentity) {
        dexcomIdentity_ = dexcomIdentity;
    }
    void GetAccountId();
    void GetSessionId();
    void GetGlucoseReading();
    void StartTimer();

private slots:
    void SetAccountId();
    void SetSessionId();
    void SetGlucoseReading();
    void replyError(QNetworkReply::NetworkError code);

signals:
    void ReadingReady();
};

#endif //HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
