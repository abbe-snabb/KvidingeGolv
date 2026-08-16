#pragma once

#include <QObject>
#include <QString>
#include <QNetworkAccessManager>

class AuthManager;

class UserService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        bool saving
        READ saving
        NOTIFY savingChanged
    )

    Q_PROPERTY(
        bool deleting
        READ deleting
        NOTIFY deletingChanged
    )

    Q_PROPERTY(
        QString errorMessage
        READ errorMessage
        NOTIFY errorMessageChanged
    )

public:
    explicit UserService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );

    bool saving() const;
    QString errorMessage() const;

    bool deleting() const;

    Q_INVOKABLE void createUser(
        const QString &name,
        const QString &username,
        const QString &password,
        const QString &email,
        const QString &jobTitle,
        const QString &role
    );

    Q_INVOKABLE void deleteUser(
        qint64 employeeId
    );

signals:
    void savingChanged();
    void errorMessageChanged();

    void userCreated();
    void deletingChanged();
    void userDeleted();
private:
    void setSaving(bool saving);
    void setErrorMessage(const QString &message);
    void setDeleting(bool deleting);
    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;

    bool m_saving = false;
    bool m_deleting = false;
    QString m_errorMessage;
};