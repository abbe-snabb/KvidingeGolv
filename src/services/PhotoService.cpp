#include "PhotoService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QBuffer>
#include <QDate>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QImageReader>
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


QString responseError(
    const QByteArray &data,
    const QString &fallback
)
{
    const QJsonDocument document =
        QJsonDocument::fromJson(
            data
        );


    if (!document.isObject())
        return fallback;


    const QJsonObject object =
        document.object();


    QString message =
        object
            .value("message")
            .toString();


    if (message.isEmpty())
    {
        message =
            object
                .value("error")
                .toString();
    }


    if (message.isEmpty())
        message = fallback;


    return message;
}

}


PhotoService::PhotoService(
    AuthManager *authManager,
    QObject *parent
)
    : QObject(parent),
      m_authManager(authManager)
{
}


QVariantList PhotoService::photos() const
{
    return m_photos;
}


bool PhotoService::loading() const
{
    return m_loading;
}


bool PhotoService::uploading() const
{
    return m_uploading;
}


QString PhotoService::errorMessage() const
{
    return m_errorMessage;
}


QString PhotoService::uploadErrorMessage() const
{
    return m_uploadErrorMessage;
}


void PhotoService::setLoading(
    bool value
)
{
    if (m_loading == value)
        return;


    m_loading = value;

    emit loadingChanged();
}


void PhotoService::setUploading(
    bool value
)
{
    if (m_uploading == value)
        return;


    m_uploading = value;

    emit uploadingChanged();
}


void PhotoService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;


    m_errorMessage = message;

    emit errorMessageChanged();
}


void PhotoService::setUploadErrorMessage(
    const QString &message
)
{
    if (m_uploadErrorMessage == message)
        return;


    m_uploadErrorMessage = message;

    emit uploadErrorMessageChanged();
}


void PhotoService::clearPhotos()
{
    m_photos.clear();

    m_pendingDownloads = 0;

    emit photosChanged();
}


void PhotoService::loadPhotos(
    qint64 workOrderId
)
{
    clearPhotos();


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
        + "/rest/v1/photos"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "work_order_id,"
        "storage_path,"
        "comment,"
        "category,"
        "photo_date,"
        "created_at"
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
        "photo_date.desc,created_at.desc"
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
        m_networkManager.get(request);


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
                    "Kunde inte hämta bilder."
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


                    QVariantMap photo;


                    photo["id"] =
                        object
                            .value("id")
                            .toVariant();


                    photo["storagePath"] =
                        path;


                    photo["comment"] =
                        object
                            .value("comment")
                            .toString();


                    photo["category"] =
                        object
                            .value("category")
                            .toString();


                    photo["date"] =
                        object
                            .value("photo_date")
                            .toString();


                    photo["localUrl"] =
                        "";


                    result.append(photo);
                }
            }


            m_photos =
                result;


            reply->deleteLater();


            emit photosChanged();


            m_pendingDownloads =
                m_photos.size();


            if (m_pendingDownloads == 0)
            {
                setLoading(false);

                return;
            }


            for (
                const QVariant &value :
                m_photos
            )
            {
                const QVariantMap photo =
                    value.toMap();


                downloadPhoto(
                    photo
                        .value("id")
                        .toLongLong(),

                    photo
                        .value("storagePath")
                        .toString()
                );
            }
        }
    );
}


void PhotoService::downloadPhoto(
    qint64 photoId,
    const QString &storagePath
)
{
    const QString urlString =
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/storage/v1/object/authenticated/"
        + "work-order-photos/"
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
            photoId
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
                    + "/work_order_photos";


                QDir().mkpath(
                    directoryPath
                );


                const QString filePath =
                    directoryPath
                    + "/photo_"
                    + QString::number(photoId)
                    + ".jpg";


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
                        m_photos
                    )
                    {
                        QVariantMap photo =
                            value.toMap();


                        if (
                            photo
                                .value("id")
                                .toLongLong()
                            == photoId
                        )
                        {
                            photo["localUrl"] =
                                QUrl::fromLocalFile(
                                    filePath
                                ).toString();
                        }


                        updated.append(photo);
                    }


                    m_photos =
                        updated;


                    emit photosChanged();
                }
            }


            reply->deleteLater();

            downloadFinished();
        }
    );
}


void PhotoService::downloadFinished()
{
    --m_pendingDownloads;


    if (m_pendingDownloads <= 0)
    {
        m_pendingDownloads = 0;

        setLoading(false);
    }
}


void PhotoService::uploadPhoto(
    qint64 workOrderId,
    const QString &fileUrl,
    const QString &comment,
    const QString &category
)
{
    if (m_uploading)
        return;


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setUploadErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }


    if (
        workOrderId <= 0 ||
        fileUrl.trimmed().isEmpty()
    )
    {
        setUploadErrorMessage(
            "Välj en bild."
        );

        return;
    }


    const QUrl sourceUrl(
        fileUrl
    );


    const QString localPath =
        sourceUrl.isLocalFile()
        ? sourceUrl.toLocalFile()
        : fileUrl;


    QImageReader reader(
        localPath
    );


    reader.setAutoTransform(
        true
    );


    QImage image =
        reader.read();


    if (image.isNull())
    {
        setUploadErrorMessage(
            "Bilden kunde inte läsas."
        );

        return;
    }


    const int maxDimension =
        1600;


    if (
        image.width() > maxDimension ||
        image.height() > maxDimension
    )
    {
        image =
            image.scaled(
                maxDimension,
                maxDimension,
                Qt::KeepAspectRatio,
                Qt::SmoothTransformation
            );
    }


    QByteArray jpgData;


    QBuffer buffer(
        &jpgData
    );


    buffer.open(
        QIODevice::WriteOnly
    );


    if (
        !image.save(
            &buffer,
            "JPG",
            82
        )
    )
    {
        setUploadErrorMessage(
            "Bilden kunde inte komprimeras."
        );

        return;
    }


    if (
        jpgData.size()
        > 6 * 1024 * 1024
    )
    {
        setUploadErrorMessage(
            "Bilden är fortfarande för stor efter komprimering."
        );

        return;
    }


    setUploading(true);

    setUploadErrorMessage("");


    m_currentWorkOrderId =
        workOrderId;


    const QString storagePath =
        "workorders/"
        + QString::number(
            workOrderId
        )
        + "/"
        + QDateTime::currentDateTimeUtc()
              .toString(
                  "yyyyMMddhhmmsszzz"
              )
        + "_"
        + QUuid::createUuid()
              .toString(
                  QUuid::WithoutBraces
              )
        + ".jpg";


    const QString uploadUrl =
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/storage/v1/object/"
        + "work-order-photos/"
        + encodedStoragePath(
            storagePath
        );


    QNetworkRequest request{
        QUrl(uploadUrl)
    };


    request.setHeader(
        QNetworkRequest::ContentTypeHeader,
        "image/jpeg"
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
            jpgData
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
            comment,
            category
        ]()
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
                const QString message =
                    responseError(
                        data,
                        "Bilden kunde inte laddas upp."
                    );


                reply->deleteLater();

                setUploading(false);

                setUploadErrorMessage(
                    message
                );

                return;
            }


            reply->deleteLater();


            QJsonObject body;


            body["work_order_id"] =
                workOrderId;


            body["storage_path"] =
                storagePath;


            body["comment"] =
                comment.trimmed().isEmpty()
                ? QJsonValue(
                      QJsonValue::Null
                  )
                : QJsonValue(
                      comment.trimmed()
                  );


            body["category"] =
                category.trimmed().isEmpty()
                ? "Övrigt"
                : category.trimmed();


            body["photo_date"] =
                QDate::currentDate()
                    .toString(
                        Qt::ISODate
                    );


            QUrl metadataUrl(
                QString::fromUtf8(
                    SupabaseConfig::Url
                )
                + "/rest/v1/photos"
            );


            QNetworkRequest metadataRequest{
                metadataUrl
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
                    const QByteArray data =
                        metadataReply
                            ->readAll();


                    const int status =
                        metadataReply
                            ->attribute(
                                QNetworkRequest::
                                    HttpStatusCodeAttribute
                            )
                            .toInt();


                    if (
                        metadataReply->error()
                            != QNetworkReply::NoError ||
                        status < 200 ||
                        status >= 300
                    )
                    {
                        const QString message =
                            responseError(
                                data,
                                "Bildinformationen kunde inte sparas."
                            );


                        metadataReply
                            ->deleteLater();


                        setUploading(false);

                        setUploadErrorMessage(
                            message
                        );

                        return;
                    }


                    metadataReply
                        ->deleteLater();


                    setUploading(false);

                    setUploadErrorMessage("");


                    emit photoUploaded();


                    loadPhotos(
                        workOrderId
                    );
                }
            );
        }
    );
}