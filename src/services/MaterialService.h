#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>
#include <QJsonValue>


class AuthManager;
class QNetworkReply;


class MaterialService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList materials
        READ materials
        NOTIFY materialsChanged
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
    explicit MaterialService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList materials() const;

    bool loading() const;

    bool saving() const;

    QString errorMessage() const;

    QString saveErrorMessage() const;


    Q_INVOKABLE void loadMaterials(
        qint64 workOrderId
    );


    Q_INVOKABLE void clearMaterials();


    Q_INVOKABLE void createMaterial(
        qint64 workOrderId,
        const QString &material,
        const QString &quantity,
        const QString &unit,
        const QString &unitPrice
    );


    Q_INVOKABLE void updateMaterial(
        qint64 materialId,
        qint64 workOrderId,
        const QString &material,
        const QString &quantity,
        const QString &unit,
        const QString &unitPrice
    );


signals:
    void materialsChanged();

    void loadingChanged();

    void savingChanged();

    void errorMessageChanged();

    void saveErrorMessageChanged();

    void materialCreated();

    void materialUpdated();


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


    void loadFinancials();


    QNetworkReply *upsertMaterialPrice(
        qint64 materialId,
        const QJsonValue &price
    );


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;

    QVariantList m_materials;

    qint64 m_currentWorkOrderId = 0;

    bool m_loading = false;

    bool m_saving = false;

    QString m_errorMessage;

    QString m_saveErrorMessage;
};