#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>


class AuthManager;


class PhotoService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList photos
        READ photos
        NOTIFY photosChanged
    )

    Q_PROPERTY(
        bool loading
        READ loading
        NOTIFY loadingChanged
    )

    Q_PROPERTY(
        bool uploading
        READ uploading
        NOTIFY uploadingChanged
    )

    Q_PROPERTY(
        QString errorMessage
        READ errorMessage
        NOTIFY errorMessageChanged
    )

    Q_PROPERTY(
        QString uploadErrorMessage
        READ uploadErrorMessage
        NOTIFY uploadErrorMessageChanged
    )


public:
    explicit PhotoService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList photos() const;

    bool loading() const;

    bool uploading() const;

    QString errorMessage() const;

    QString uploadErrorMessage() const;


    Q_INVOKABLE void loadPhotos(
        qint64 workOrderId
    );


    Q_INVOKABLE void clearPhotos();


    Q_INVOKABLE void uploadPhoto(
        qint64 workOrderId,
        const QString &fileUrl,
        const QString &comment,
        const QString &category
    );


signals:
    void photosChanged();

    void loadingChanged();

    void uploadingChanged();

    void errorMessageChanged();

    void uploadErrorMessageChanged();

    void photoUploaded();


private:
    void setLoading(
        bool value
    );

    void setUploading(
        bool value
    );

    void setErrorMessage(
        const QString &message
    );

    void setUploadErrorMessage(
        const QString &message
    );


    void downloadPhoto(
        qint64 photoId,
        const QString &storagePath
    );


    void downloadFinished();


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;

    QVariantList m_photos;

    qint64 m_currentWorkOrderId = 0;

    int m_pendingDownloads = 0;

    bool m_loading = false;

    bool m_uploading = false;

    QString m_errorMessage;

    QString m_uploadErrorMessage;
};