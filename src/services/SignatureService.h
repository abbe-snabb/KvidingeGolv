#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>


class AuthManager;


class SignatureService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList signatures
        READ signatures
        NOTIFY signaturesChanged
    )

    Q_PROPERTY(
        bool loading
        READ loading
        NOTIFY loadingChanged
    )

    Q_PROPERTY(
        bool saving
        READ saving
        NOTIFY savingChanged
    )

    Q_PROPERTY(
        QString errorMessage
        READ errorMessage
        NOTIFY errorMessageChanged
    )

    Q_PROPERTY(
        QString saveErrorMessage
        READ saveErrorMessage
        NOTIFY saveErrorMessageChanged
    )


public:
    explicit SignatureService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList signatures() const;

    bool loading() const;

    bool saving() const;

    QString errorMessage() const;

    QString saveErrorMessage() const;


    Q_INVOKABLE void loadSignatures(
        qint64 workOrderId
    );


    Q_INVOKABLE void clearSignatures();


    Q_INVOKABLE void createSignature(
        qint64 workOrderId,
        const QString &customerName,
        const QString &dataUrl
    );


signals:
    void signaturesChanged();

    void loadingChanged();

    void savingChanged();

    void errorMessageChanged();

    void saveErrorMessageChanged();

    void signatureCreated();


private:
    void setLoading(
        bool value
    );

    void setSaving(
        bool value
    );

    void setErrorMessage(
        const QString &message
    );

    void setSaveErrorMessage(
        const QString &message
    );


    void downloadSignature(
        qint64 signatureId,
        const QString &storagePath
    );


    void downloadFinished();


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;

    QVariantList m_signatures;

    qint64 m_currentWorkOrderId = 0;

    int m_pendingDownloads = 0;

    bool m_loading = false;

    bool m_saving = false;

    QString m_errorMessage;

    QString m_saveErrorMessage;
};