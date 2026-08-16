#include "UserService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QJsonDocument>
#include <QJsonObject>

#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>


UserService::UserService(
    AuthManager *authManager,
    QObject *parent
)
    : QObject(parent),
      m_authManager(authManager)
{
}


bool UserService::saving() const
{
    return m_saving;
}

bool UserService::deleting() const
{
    return m_deleting;
}

QString UserService::errorMessage() const
{
    return m_errorMessage;
}


void UserService::setSaving(bool saving)
{
    if (m_saving == saving)
        return;

    m_saving = saving;
    emit savingChanged();
}

void UserService::setDeleting(bool deleting)
{
    if (m_deleting == deleting)
        return;

    m_deleting = deleting;

    emit deletingChanged();
}

void UserService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;

    m_errorMessage = message;
    emit errorMessageChanged();
}


void UserService::createUser(
    const QString &name,
    const QString &username,
    const QString &password,
    const QString &email,
    const QString &jobTitle,
    const QString &role
)
{
    if (m_saving)
        return;


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }


    if (
        name.trimmed().isEmpty() ||
        username.trimmed().isEmpty() ||
        password.isEmpty()
    )
    {
        setErrorMessage(
            "Namn, användarnamn och lösenord måste anges."
        );

        return;
    }


    setSaving(true);
    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/functions/v1/create-profile"
    );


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

    request.setRawHeader(
        "Authorization",
        QByteArray("Bearer ")
        + m_authManager
              ->accessToken()
              .toUtf8()
    );


    QJsonObject body;

    body["name"] =
        name.trimmed();

    body["username"] =
        username.trimmed().toLower();

    body["password"] =
        password;

    body["email"] =
        email.trimmed();

    body["jobTitle"] =
        jobTitle.trimmed();

    body["role"] =
        role;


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
            const QByteArray responseData =
                reply->readAll();

            const int statusCode =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );

            const QJsonObject object =
                document.isObject()
                ? document.object()
                : QJsonObject();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                QString message =
                    object
                        .value("error")
                        .toString();

                if (message.isEmpty())
                {
                    message =
                        "Kunde inte skapa användaren.";
                }

                reply->deleteLater();

                setSaving(false);
                setErrorMessage(message);

                return;
            }


            reply->deleteLater();

            setSaving(false);
            setErrorMessage("");

            emit userCreated();
        }
    );
}
void UserService::deleteUser(
    qint64 employeeId
)
{
    if (m_deleting)
        return;

    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }

    if (employeeId <= 0)
    {
        setErrorMessage(
            "Ogiltigt personal-ID."
        );

        return;
    }

    setDeleting(true);
    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/functions/v1/delete-profile"
    );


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

    request.setRawHeader(
        "Authorization",
        QByteArray("Bearer ")
        + m_authManager
              ->accessToken()
              .toUtf8()
    );


    QJsonObject body;

    body["employeeId"] =
        employeeId;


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
            const QByteArray responseData =
                reply->readAll();

            const int statusCode =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );

            const QJsonObject object =
                document.isObject()
                ? document.object()
                : QJsonObject();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                QString message =
                    object
                        .value("error")
                        .toString();

                if (message.isEmpty())
                {
                    message =
                        "Kunde inte ta bort användaren.";
                }

                reply->deleteLater();

                setDeleting(false);
                setErrorMessage(message);

                return;
            }


            reply->deleteLater();

            setDeleting(false);
            setErrorMessage("");

            emit userDeleted();
        }
    );
}