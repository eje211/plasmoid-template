#include "DexcomMonitor.h"

static const int FETCH_INTERVAL_MS = 5 * 60 * 1000; // 5 minutes

DexcomMonitor::DexcomMonitor(QObject *parent):
    QObject(parent),
    timer_(new QTimer(this)) {
    connect(timer_, &QTimer::timeout, this, [this]() {
        if (client_) client_->fetchAll();
    });
}

QString DexcomMonitor::reading() const { return reading_; }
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

void DexcomMonitor::onGlucoseReadingReady(const GlucoseReading& glucoseReading)
{
    reading_ = QString("%1 mg/dL %2").arg(glucoseReading.mg).arg(glucoseReading.trendSymbol());
    error_.clear();
    emit readingChanged();
}


void DexcomMonitor::onFetchError(const QString &message)
{
    error_ = message;
    emit errorChanged();
}