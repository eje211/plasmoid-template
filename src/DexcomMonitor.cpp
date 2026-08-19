#include "DexcomMonitor.h"


/*!
 * Standard QObject constructor.
 * Initializes and connects the time that will be used to
 * regularly refresh the data.
 * @param parent The parent QObject.
 */
DexcomMonitor::DexcomMonitor(QObject *parent):
    QObject(parent),
    timer_(new QTimer(this)) {
    connect(timer_, &QTimer::timeout, this, [this]() {
        if (client_) client_->fetchAll();
    });
}

//! Getter for the current error state.
QString DexcomMonitor::error() const { return error_; }

/*!
 * Called by QML to start the data update process.
 * @param username The user's Dexcom login username.
 * @param password The user's Dexcom login password.
 */
void DexcomMonitor::start(const QString &username, const QString &password)
{
    qDebug() << "DexcomMonitor::start called, username empty:" << username.isEmpty();
    delete client_;
    client_ = new DexcomClient(DexcomIdentity(username, password), US);
    connect(client_, &DexcomClient::glucoseReadingReady, this, &DexcomMonitor::onGlucoseReadingReady);
    connect(client_, &DexcomClient::fetchError, this, &DexcomMonitor::onFetchError);

    client_->fetchAll();
    timer_->start(FETCH_INTERVAL_MS);
}

/*!
 *
 * @param graphData What do when there is a glucose reading ready to send.
 */
void DexcomMonitor::onGlucoseReadingReady(
        const QList<GlucoseReading*>& graphData) {
    qDebug() << "DexcomMonitor::onGlucoseReadingReady called, graphData size:" << graphData.size();
    GlucoseReading *glucoseReading = graphData.last();
    trend_ = glucoseReading->trend();
    graphData_ = graphData;
    error_.clear();
    emit graphDataChanged();
    emit errorChanged();
    emit trendChanged();
}

/*!
 * Set a description of the current error state and
 * and emit a signal to listeners.
 * @param message The current error state of the widget.
 */
void DexcomMonitor::onFetchError(const QString &message) {
    qDebug() << "DexcomMonitor::onFetchError:" << message;
    error_ = message;
    emit errorChanged();
}

/*!
 *
 * @return Getter for the current trend.
 */
QString DexcomMonitor::trend() const {
    return trend_;
}

/*!
 *
 * @return Getter for the latest graph data.
 */
QList<GlucoseReading*> DexcomMonitor::graphData() const {
    return graphData_;
}