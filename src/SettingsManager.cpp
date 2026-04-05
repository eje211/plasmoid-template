//
// Created by eeytan on 2026-04-02.
//

#include "SettingsManager.h"

#include <QCoreApplication>
#include <qt6keychain/keychain.h>

static const char *KEYCHAIN_SERVICE = "org.kde.plasma.dexcommonitor";
static const char *KEYCHAIN_KEY = "Password";

SettingsManager::SettingsManager(QObject *parent)
    : QObject(parent)
{
    loadPassword();
}

QString SettingsManager::password() const
{
    return m_password;
}

void SettingsManager::savePassword(const QString &password)
{
    auto *job = new QKeychain::WritePasswordJob(KEYCHAIN_SERVICE, this);    job->setKey(KEYCHAIN_KEY);
    job->setTextData(password);
    connect(job, &QKeychain::WritePasswordJob::finished, this, [this, job, password]() {
        if (job->error() == QKeychain::NoError) {
            m_password = password;
            emit passwordChanged();
        }
    });
    job->start();
}

void SettingsManager::loadPassword()
{
    auto *job = new QKeychain::ReadPasswordJob(KEYCHAIN_SERVICE, this);
    job->setKey(KEYCHAIN_KEY);
    connect(job, &QKeychain::ReadPasswordJob::finished, this, [this, job]() {
        qDebug() << "KWallet job finished, error:" << job->error() << job->errorString();
        qDebug() << "Password retrieved, length:" << job->textData().length();
        if (job->error() == QKeychain::NoError) {
            m_password = job->textData();
            emit passwordChanged();
        }
    });
    job->start();
}

SettingsManager *SettingsManager::create(QQmlEngine *engine, QJSEngine *scriptEngine)
{
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)
    static SettingsManager instance;
    return &instance;
}