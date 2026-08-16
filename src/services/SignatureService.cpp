#include "SignatureService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QStandardPaths>
#include <QUrl>
#include <QUrlQuery>
#include <QUuid>
#include <QVariantMap>


namespace
{

QString encodedStoragePath(
    const QString &path
)
{
    return QString::fromLatin1(
        QUrl::toPercentEncoding(
            path,
            "/"
        )
    );
}

}


SignatureService::SignatureService(
    AuthManager *authManager,
    QObject *parent
)
    : QObject(parent),
      m_authManager(authManager)
{
}


QVariantList SignatureService::signatures() const
{
    return m_signatures;
}


bool SignatureService::loading() const
{
    return m_loading;
}


bool SignatureService::saving() const
{
    return m_saving;
}


QString SignatureService::errorMessage() const
{
    return m_errorMessage;
}


QString SignatureService::saveErrorMessage() const
{
    return m_saveErrorMessage;
}


void SignatureService::setLoading(
    bool value
)
{
    if (m_loading == value)
        return;


    m_loading = value;

    emit loadingChanged();
}


void SignatureService::setSaving(
    bool value
)
{
    if (m_saving == value)
        return;


    m_saving = value;

    emit savingChanged();
}


void SignatureService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;


    m_errorMessage = message;

    emit errorMessageChanged();
}


void SignatureService::setSaveErrorMessage(
    const QString &message
)
{
    if (m_saveErrorMessage == message)
        return;


    m_saveErrorMessage = message;

    emit saveErrorMessageChanged();
}


void SignatureService::clearSignatures()
{
    m_signatures.clear();

    m_pendingDownloads = 0;

    emit signaturesChanged();
}


void SignatureService::loadSignatures(
    qint64 workOrderId
)
{
    clearSignatures();


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    if (workOrderId <= 0)
        return;


    m_currentWorkOrderId =
        workOrderId;


    setLoading(true);

    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/customer_signatures"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "work_order_id,"
        "customer_name,"
        "storage_path,"
        "signed_at"
    );


    query.addQueryItem(
        "work_order_id",
        "eq."
        + QString::number(
            workOrderId
        )
    );


    query.addQueryItem(
        "storage_path",
        "not.is.null"
    );


    query.addQueryItem(
        "order",
        "signed_at.desc"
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
        + m_authManager
              ->accessToken()
              .toUtf8()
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


            const int status =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                status < 200 ||
                status >= 300
            )
            {
                reply->deleteLater();

                setLoading(false);

                setErrorMessage(
                    "Kunde inte hämta signaturer."
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            QVariantList result;


            if (document.isArray())
            {
                for (
                    const QJsonValue &value :
                    document.array()
                )
                {
                    const QJsonObject object =
                        value.toObject();


                    const QString path =
                        object
                            .value("storage_path")
                            .toString();


                    if (path.isEmpty())
                        continue;


                    QVariantMap signature;


                    signature["id"] =
                        object
                            .value("id")
                            .toVariant();


                    signature["customerName"] =
                        object
                            .value("customer_name")
                            .toString();


                    const QDateTime signedAt =
                        QDateTime::fromString(
                            object
                                .value("signed_at")
                                .toString(),
                            Qt::ISODate
                        );


                    signature["signedAt"] =
                        signedAt.isValid()
                        ? signedAt
                              .toLocalTime()
                              .toString(
                                  "yyyy-MM-dd HH:mm"
                              )
                        : object
                              .value("signed_at")
                              .toString();


                    signature["storagePath"] =
                        path;


                    signature["localUrl"] =
                        "";


                    result.append(
                        signature
                    );
                }
            }


            m_signatures =
                result;


            reply->deleteLater();


            emit signaturesChanged();


            m_pendingDownloads =
                m_signatures.size();


            if (m_pendingDownloads == 0)
            {
                setLoading(false);

                return;
            }


            for (
                const QVariant &value :
                m_signatures
            )
            {
                const QVariantMap signature =
                    value.toMap();


                downloadSignature(
                    signature
                        .value("id")
                        .toLongLong(),

                    signature
                        .value("storagePath")
                        .toString()
                );
            }
        }
    );
}


void SignatureService::downloadSignature(
    qint64 signatureId,
    const QString &storagePath
)
{
    const QString urlString =
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/storage/v1/object/authenticated/"
        + "work-order-signatures/"
        + encodedStoragePath(
            storagePath
        );


    QNetworkRequest request{
        QUrl(urlString)
    };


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


    QNetworkReply *reply =
        m_networkManager.get(
            request
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [
            this,
            reply,
            signatureId
        ]()
        {
            const QByteArray data =
                reply->readAll();


            if (
                reply->error()
                    == QNetworkReply::NoError &&
                !data.isEmpty()
            )
            {
                const QString directoryPath =
                    QStandardPaths::writableLocation(
                        QStandardPaths::CacheLocation
                    )
                    + "/signatures";


                QDir().mkpath(
                    directoryPath
                );


                const QString filePath =
                    directoryPath
                    + "/signature_"
                    + QString::number(
                        signatureId
                    )
                    + ".png";


                QFile file(filePath);


                if (
                    file.open(
                        QIODevice::WriteOnly
                    )
                )
                {
                    file.write(data);

                    file.close();


                    QVariantList updated;


                    for (
                        const QVariant &value :
                        m_signatures
                    )
                    {
                        QVariantMap signature =
                            value.toMap();


                        if (
                            signature
                                .value("id")
                                .toLongLong()
                            == signatureId
                        )
                        {
                            signature["localUrl"] =
                                QUrl::fromLocalFile(
                                    filePath
                                ).toString();
                        }


                        updated.append(
                            signature
                        );
                    }


                    m_signatures =
                        updated;


                    emit signaturesChanged();
                }
            }


            reply->deleteLater();

            downloadFinished();
        }
    );
}


void SignatureService::downloadFinished()
{
    --m_pendingDownloads;


    if (m_pendingDownloads <= 0)
    {
        m_pendingDownloads = 0;

        setLoading(false);
    }
}


void SignatureService::createSignature(
    qint64 workOrderId,
    const QString &customerName,
    const QString &dataUrl
)
{
    if (m_saving)
        return;


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setSaveErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }


    if (
        workOrderId <= 0 ||
        customerName.trimmed().isEmpty()
    )
    {
        setSaveErrorMessage(
            "Kundnamn måste anges."
        );

        return;
    }


    const int commaIndex =
        dataUrl.indexOf(',');


    if (commaIndex < 0)
    {
        setSaveErrorMessage(
            "Signaturen kunde inte läsas."
        );

        return;
    }


    const QByteArray pngData =
        QByteArray::fromBase64(
            dataUrl
                .mid(
                    commaIndex + 1
                )
                .toUtf8()
        );


    if (pngData.isEmpty())
    {
        setSaveErrorMessage(
            "Signaturen är tom."
        );

        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    m_currentWorkOrderId =
        workOrderId;


    const QString storagePath =
        "workorders/"
        + QString::number(
            workOrderId
        )
        + "/signature_"
        + QDateTime::currentDateTimeUtc()
              .toString(
                  "yyyyMMddhhmmsszzz"
              )
        + "_"
        + QUuid::createUuid()
              .toString(
                  QUuid::WithoutBraces
              )
        + ".png";


    const QString urlString =
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/storage/v1/object/"
        + "work-order-signatures/"
        + encodedStoragePath(
            storagePath
        );


    QNetworkRequest request{
        QUrl(urlString)
    };


    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "image/png"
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


    request.setRawHeader(
        "x-upsert",
        "false"
    );


    QNetworkReply *reply =
        m_networkManager.post(
            request,
            pngData
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [
            this,
            reply,
            workOrderId,
            storagePath,
            customerName
        ]()
        {
            const int status =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            reply->readAll();


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                status < 200 ||
                status >= 300
            )
            {
                reply->deleteLater();

                setSaving(false);

                setSaveErrorMessage(
                    "Signaturen kunde inte laddas upp."
                );

                return;
            }


            reply->deleteLater();


            QJsonObject body;


            body["work_order_id"] =
                workOrderId;


            body["customer_name"] =
                customerName.trimmed();


            body["storage_path"] =
                storagePath;


            QNetworkRequest metadataRequest{
                QUrl(
                    QString::fromUtf8(
                        SupabaseConfig::Url
                    )
                    + "/rest/v1/customer_signatures"
                )
            };


            metadataRequest.setHeader(
                QNetworkRequest::
                    ContentTypeHeader,
                "application/json"
            );


            metadataRequest.setRawHeader(
                "apikey",
                QByteArray(
                    SupabaseConfig::
                        PublishableKey
                )
            );


            metadataRequest.setRawHeader(
                "Authorization",
                QByteArray("Bearer ")
                + m_authManager
                      ->accessToken()
                      .toUtf8()
            );


            metadataRequest.setRawHeader(
                "Prefer",
                "return=minimal"
            );


            QNetworkReply *metadataReply =
                m_networkManager.post(
                    metadataRequest,
                    QJsonDocument(body)
                        .toJson()
                );


            connect(
                metadataReply,
                &QNetworkReply::finished,
                this,
                [
                    this,
                    metadataReply,
                    workOrderId
                ]()
                {
                    const int status =
                        metadataReply
                            ->attribute(
                                QNetworkRequest::
                                    HttpStatusCodeAttribute
                            )
                            .toInt();


                    metadataReply
                        ->readAll();


                    if (
                        metadataReply->error()
                            != QNetworkReply::NoError ||
                        status < 200 ||
                        status >= 300
                    )
                    {
                        metadataReply
                            ->deleteLater();


                        setSaving(false);

                        setSaveErrorMessage(
                            "Signaturen laddades upp men kunde inte registreras."
                        );

                        return;
                    }


                    metadataReply
                        ->deleteLater();


                    setSaving(false);

                    setSaveErrorMessage("");


                    emit signatureCreated();


                    loadSignatures(
                        workOrderId
                    );
                }
            );
        }
    );
}