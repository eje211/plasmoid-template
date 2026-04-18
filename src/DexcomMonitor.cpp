#include "DexcomMonitor.h"

DexcomMonitor::DexcomMonitor(QObject *parent):
    QObject(parent),
    timer_(new QTimer(this)) {
    connect(timer_, &QTimer::timeout, this, [this]() {
        if (client_) client_->fetchAll();
    });
}

QString DexcomMonitor::error() const { return error_; }

void DexcomMonitor::start(const QString &username, const QString &password)
{
    delete client_;
    client_ = new DexcomClient(DexcomIdentity(username, password), US);
    connect(client_, &DexcomClient::glucoseReadingReady, this, &DexcomMonitor::onGlucoseReadingReady);
    connect(client_, &DexcomClient::fetchError, this, &DexcomMonitor::onFetchError);

    client_->fetchAll();
    timer_->start(FETCH_INTERVAL_MS);
}

void DexcomMonitor::onGlucoseReadingReady(
        const QList<GlucoseReading*>& graphData) {
    GlucoseReading *glucoseReading = graphData.last();
    trend_ = glucoseReading->trend();
    graphData_ = graphData;
    error_.clear();
    emit graphDataChanged();
    emit glucoseReading->trendChanged();
    emit errorChanged();
    emit trendChanged();
}

void DexcomMonitor::onFetchError(const QString &message) {
    error_ = message;
    emit errorChanged();
}

QString DexcomMonitor::unit() const {
    return mg_dl_ ? "mg/dL" : "mmol/L";
}

QString DexcomMonitor::trend() const {
    return trend_;
}

QList<GlucoseReading*> DexcomMonitor::graphData() const {
    return graphData_;
}