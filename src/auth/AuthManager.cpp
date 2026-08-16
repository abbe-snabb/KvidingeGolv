#include "AuthManager.h"

#include "../config/SupabaseConfig.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>


AuthManager::AuthManager(
    QObject *parent
)
    : QObject(parent)
{
}


// =========================================================
// GETTERS
// =========================================================

bool AuthManager::loading() const
{
    return m_loading;
}


QString AuthManager::currentName() const
{
    return m_currentName;
}


QString AuthManager::currentRole() const
{
    return m_currentRole;
}


qint64 AuthManager::currentEmployeeId() const
{
    return m_currentEmployeeId;
}


QString AuthManager::accessToken() const
{
    return m_accessToken;
}


// =========================================================
// SET LOADING
// =========================================================

void AuthManager::setLoading(
    bool loading
)
{
    if (m_loading == loading)
        return;

    m_loading = loading;

    emit loadingChanged();
}


// =========================================================
// LOGIN
// =========================================================

void AuthManager::login(
    const QString &username,
    const QString &password
)
{
    if (m_loading)
        return;


    const QString cleanUsername =
        username
            .trimmed()
            .toLower();


    if (
        cleanUsername.isEmpty() ||
        password.isEmpty()
    )
    {
        emit loginFailed(
            "Ange användarnamn och lösenord."
        );

        return;
    }


    setLoading(true);


    m_accessToken.clear();

    m_refreshToken.clear();

    m_currentName.clear();

    m_currentRole.clear();

    m_currentEmployeeId = 0;


    const QString email =
        cleanUsername
        + "@auth.kvidingegolv.se";


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/auth/v1/token"
    );


    QUrlQuery query;

    query.addQueryItem(
        "grant_type",
        "password"
    );

    url.setQuery(query);


    QNetworkRequest request(url);


    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "application/json"
    );


    request.setRawHeader(
        "apikey",
        QByteArray(
            SupabaseConfig::PublishableKey
        )
    );


    QJsonObject body;

    body["email"] =
        email;

    body["password"] =
        password;


    QNetworkReply *reply =
        m_networkManager.post(
            request,
            QJsonDocument(body).toJson()
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [this, reply]()
        {
            const QByteArray data =
                reply->readAll();


            const int statusCode =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                reply->deleteLater();

                setLoading(false);

                emit loginFailed(
                    "Fel användarnamn eller lösenord."
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (!document.isObject())
            {
                reply->deleteLater();

                setLoading(false);

                emit loginFailed(
                    "Ogiltigt svar från servern."
                );

                return;
            }


            const QJsonObject object =
                document.object();


            m_accessToken =
                object
                    .value("access_token")
                    .toString();


            m_refreshToken =
                object
                    .value("refresh_token")
                    .toString();


            const QJsonObject user =
                object
                    .value("user")
                    .toObject();


            const QString userId =
                user
                    .value("id")
                    .toString();


            reply->deleteLater();


            if (
                m_accessToken.isEmpty() ||
                userId.isEmpty()
            )
            {
                setLoading(false);

                emit loginFailed(
                    "Inloggningen kunde inte slutföras."
                );

                return;
            }


            loadProfile(
                userId
            );
        }
    );
}


// =========================================================
// LOAD PROFILE
// =========================================================

void AuthManager::loadProfile(
    const QString &userId
)
{
    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/profiles"
    );


    QUrlQuery query;


    query.addQueryItem(
        "id",
        "eq." + userId
    );


    query.addQueryItem(
        "select",
        "username,name,role,employee_id"
    );


    url.setQuery(query);


    QNetworkRequest request(url);


    request.setRawHeader(
        "apikey",
        QByteArray(
            SupabaseConfig::PublishableKey
        )
    );


    request.setRawHeader(
        "Authorization",
        QByteArray("Bearer ")
        + m_accessToken.toUtf8()
    );


    QNetworkReply *reply =
        m_networkManager.get(
            request
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [this, reply]()
        {
            const QByteArray data =
                reply->readAll();


            const int statusCode =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                reply->deleteLater();

                setLoading(false);

                emit loginFailed(
                    "Kunde inte läsa användarprofilen."
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (
                !document.isArray() ||
                document.array().isEmpty()
            )
            {
                reply->deleteLater();

                setLoading(false);

                emit loginFailed(
                    "Ingen användarprofil hittades."
                );

                return;
            }


            const QJsonObject profile =
                document.array()
                    .first()
                    .toObject();


            m_currentName =
                profile
                    .value("name")
                    .toString();


            m_currentRole =
                profile
                    .value("role")
                    .toString();


            m_currentEmployeeId =
                profile
                    .value("employee_id")
                    .toVariant()
                    .toLongLong();


            reply->deleteLater();


            setLoading(false);


            emit userChanged();

            emit loginSucceeded();
        }
    );
}


// =========================================================
// LOGOUT
// =========================================================

void AuthManager::logout()
{
    m_accessToken.clear();

    m_refreshToken.clear();

    m_currentName.clear();

    m_currentRole.clear();

    m_currentEmployeeId = 0;


    setLoading(false);


    emit userChanged();

    emit loggedOut();
}