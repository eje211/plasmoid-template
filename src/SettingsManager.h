//
// Created by eeytan on 2026-04-02.
//

#ifndef HELLO_WORLD_PLASMOID_SETTINGSMANAGER_H
#define HELLO_WORLD_PLASMOID_SETTINGSMANAGER_H

#include <QtQml/qqmlregistration.h>
#include <QQmlEngine>
#include <KSharedConfig>
#include <KConfigGroup>

class SettingsManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString password READ password NOTIFY passwordChanged)

public:
    static SettingsManager *create(QQmlEngine *engine, QJSEngine *scriptEngine);
    explicit SettingsManager(QObject *parent = nullptr);

    QString password() const;

    Q_INVOKABLE void savePassword(const QString &password);
    Q_INVOKABLE void loadPassword();

signals:
    void passwordChanged();

private:
    QString m_password;
};



#endif //HELLO_WORLD_PLASMOID_SETTINGSMANAGER_H
