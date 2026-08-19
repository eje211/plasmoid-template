//
// Created by eeytan on 2026-04-02.
//

#ifndef HELLO_WORLD_PLASMOID_SETTINGS_MANAGER_H
#define HELLO_WORLD_PLASMOID_SETTINGS_MANAGER_H

#include <QtQml/qqmlregistration.h>
#include <QQmlEngine>

/*!
 * This class is used to save the password in the KDE wallet, as opposed to
 * plain text. The password should never be stored as plain text anywhere.
 */
class SettingsManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

    Q_PROPERTY(QString password READ password NOTIFY passwordChanged)

public:
    static SettingsManager *create(QQmlEngine *engine, QJSEngine *scriptEngine);
    explicit SettingsManager(QObject *parent = nullptr);

    [[nodiscard]]
    QString password() const;

    Q_INVOKABLE void savePassword(const QString &password);
    Q_INVOKABLE void loadPassword();

signals:
    void passwordChanged();

private:
    //! The actual, unencrypted password.
    QString m_password;
};



#endif //HELLO_WORLD_PLASMOID_SETTINGS_MANAGER_H
