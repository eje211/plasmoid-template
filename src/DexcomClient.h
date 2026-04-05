/*
  Dexcom_follow.h - Library for following blood glucous levels of a dexcom sensor remotely.
  Created by Michael J. Hynes 1st August 2023.
  Released into the public domain.
*/

#ifndef HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
#define HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H

#include <QNetworkReply>
#include <QObject>

#include "Constants.h"
#include "DexcomIdentity.h"
#include "GlucoseReading.h"

class DexcomClient: public QObject {
    Q_OBJECT

public:
    explicit DexcomClient(const DexcomIdentity& dexcom_identity, LOCATION location=US);
    [[nodiscard]]
    DexcomIdentity const& dexcomIdentity() const {
        return dexcomIdentity_;
    }
    void dexcomIdentity(DexcomIdentity const& dexcomIdentity) {
        dexcomIdentity_ = dexcomIdentity;
    }

    void fetchAll();

signals:
    void glucoseReadingReady(GlucoseReading reading);
    void fetchError(const QString &message);

private:
    DexcomIdentity dexcomIdentity_;
    LOCATION location_;
    QNetworkAccessManager *manager_ = new QNetworkAccessManager(this);

    void GetAccountId();
    void GetSessionId();
    void GetGlucoseReading();

private slots:
    void SetAccountId();
    void SetSessionId();
    void SetGlucoseReading();
    void replyError(QNetworkReply::NetworkError code);
};

#endif //HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
