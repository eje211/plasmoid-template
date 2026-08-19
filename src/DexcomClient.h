#ifndef HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
#define HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H

#include <QNetworkReply>
#include <QObject>

#include "Constants.h"
#include "DexcomIdentity.h"
#include "GlucoseReading.h"


/*!
 * Used to actually communicate with Dexcom through the direct API.
 */
class DexcomClient: public QObject {
    Q_OBJECT

public:
    // TODO: Give an option to change the location in the configuration interface.
    explicit DexcomClient(const DexcomIdentity& dexcom_identity, LOCATION location=US);
    [[nodiscard]]
    DexcomIdentity const& dexcomIdentity() const {
        return dexcomIdentity_;
    }
    void dexcomIdentity(DexcomIdentity const& dexcomIdentity) {
        dexcomIdentity_ = dexcomIdentity;
    }


    //! Get the graph data from one method.
    void fetchAll();

signals:
    void glucoseReadingReady(QList<GlucoseReading*> graphData);
    void graphDataReady(QList<GlucoseReading*> graphData);
    void fetchError(const QString &message);

private:
    //! A representation of the user's identity in the Dexcom API.
    DexcomIdentity dexcomIdentity_;
    //! In which of the three possible server groups we are currently located.
    LOCATION location_;
    QNetworkAccessManager *manager_ = new QNetworkAccessManager(this);

    //! Get an account UUID from the username and password.
    void GetAccountId();
    //! Get a temporary session UUID from the account UUID.
    void GetSessionId();
    //! Use the session UUID to fetch results.
    void GetGlucoseReading();

private slots:
    void SetAccountId();
    void SetSessionId();
    void SetGlucoseReading();
    void replyError(QNetworkReply::NetworkError code);
};

#endif //HELLO_WORLD_PLASMOID_DEXCOM_FOLLOW_H
