#pragma once

#include <QObject>
#include <QString>
#include <QNetworkAccessManager>
#include <QtGlobal>


class AuthManager : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        bool loading
        READ loading
        NOTIFY loadingChanged
    )

    Q_PROPERTY(
        QString currentName
        READ currentName
        NOTIFY userChanged
    )

    Q_PROPERTY(
        QString currentRole
        READ currentRole
        NOTIFY userChanged
    )

    Q_PROPERTY(
        qint64 currentEmployeeId
        READ currentEmployeeId
        NOTIFY userChanged
    )


public:
    explicit AuthManager(
        QObject *parent = nullptr
    );


    bool loading() const;

    QString currentName() const;

    QString currentRole() const;

    qint64 currentEmployeeId() const;

    QString accessToken() const;


    Q_INVOKABLE void login(
        const QString &username,
        const QString &password
    );


    Q_INVOKABLE void logout();


signals:
    void loginSucceeded();

    void loginFailed(
        const QString &message
    );

    void loggedOut();

    void loadingChanged();

    void userChanged();


private:
    void loadProfile(
        const QString &userId
    );

    void setLoading(
        bool loading
    );


    QNetworkAccessManager m_networkManager;


    bool m_loading = false;


    QString m_accessToken;

    QString m_refreshToken;


    QString m_currentName;

    QString m_currentRole;


    qint64 m_currentEmployeeId = 0;
};