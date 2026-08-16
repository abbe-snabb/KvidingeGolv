#include "MaterialService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QVariantMap>
#include <QHash>


namespace
{

QString responseError(
    const QByteArray &data,
    const QString &fallback
)
{
    const QJsonDocument document =
        QJsonDocument::fromJson(data);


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
                .value("details")
                .toString();
    }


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


bool parsePositiveNumber(
    const QString &text,
    double &result
)
{
    QString value =
        text.trimmed();


    value.replace(",", ".");


    bool ok = false;


    result =
        value.toDouble(&ok);


    return ok && result > 0.0;
}


bool parsePrice(
    const QString &text,
    QJsonValue &result
)
{
    QString value =
        text.trimmed();


    if (value.isEmpty())
    {
        result =
            QJsonValue(
                QJsonValue::Null
            );

        return true;
    }


    value.replace(",", ".");


    bool ok = false;


    const double number =
        value.toDouble(&ok);


    if (
        !ok ||
        number < 0.0
    )
    {
        return false;
    }


    result = number;

    return true;
}

}


// =========================================================
// CONSTRUCTOR
// =========================================================

MaterialService::MaterialService(
    AuthManager *authManager,
    QObject *parent
)
    : QObject(parent),
      m_authManager(authManager)
{
}


// =========================================================
// GETTERS
// =========================================================

QVariantList MaterialService::materials() const
{
    return m_materials;
}


bool MaterialService::loading() const
{
    return m_loading;
}


bool MaterialService::saving() const
{
    return m_saving;
}


QString MaterialService::errorMessage() const
{
    return m_errorMessage;
}


QString MaterialService::saveErrorMessage() const
{
    return m_saveErrorMessage;
}


// =========================================================
// SETTERS
// =========================================================

void MaterialService::setLoading(
    bool value
)
{
    if (m_loading == value)
        return;


    m_loading = value;

    emit loadingChanged();
}


void MaterialService::setSaving(
    bool value
)
{
    if (m_saving == value)
        return;


    m_saving = value;

    emit savingChanged();
}


void MaterialService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;


    m_errorMessage = message;

    emit errorMessageChanged();
}


void MaterialService::setSaveErrorMessage(
    const QString &message
)
{
    if (m_saveErrorMessage == message)
        return;


    m_saveErrorMessage = message;

    emit saveErrorMessageChanged();
}


// =========================================================
// CLEAR
// =========================================================

void MaterialService::clearMaterials()
{
    m_materials.clear();

    m_currentWorkOrderId = 0;

    emit materialsChanged();
}


// =========================================================
// LOAD MATERIALS
// =========================================================

void MaterialService::loadMaterials(
    qint64 workOrderId
)
{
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


    if (workOrderId <= 0)
    {
        setErrorMessage(
            "Ogiltigt arbetsorder-ID."
        );

        return;
    }


    m_currentWorkOrderId =
        workOrderId;


    setLoading(true);

    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/materials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "work_order_id,"
        "material,"
        "quantity,"
        "unit,"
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
        "order",
        "id.asc"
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
                const QString message =
                    responseError(
                        data,
                        "Kunde inte hämta material."
                    );


                reply->deleteLater();


                setLoading(false);

                setErrorMessage(message);

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (!document.isArray())
            {
                reply->deleteLater();

                setLoading(false);

                setErrorMessage(
                    "Ogiltigt svar från servern."
                );

                return;
            }


            QVariantList result;


            for (
                const QJsonValue &value :
                document.array()
            )
            {
                const QJsonObject object =
                    value.toObject();


                QVariantMap material;


                material["id"] =
                    object
                        .value("id")
                        .toVariant();


                material["workOrderId"] =
                    object
                        .value("work_order_id")
                        .toVariant();


                material["material"] =
                    object
                        .value("material")
                        .toString();


                material["quantity"] =
                    object
                        .value("quantity")
                        .toDouble();


                material["unit"] =
                    object
                        .value("unit")
                        .toString();


                material["unitPrice"] =
                    "";


                material["totalPrice"] =
                    "";


                result.append(material);
            }


            m_materials =
                result;


            reply->deleteLater();


            emit materialsChanged();


            if (
                m_authManager->currentRole()
                    == "owner" &&
                !m_materials.isEmpty()
            )
            {
                loadFinancials();

                return;
            }


            setLoading(false);
        }
    );
}


// =========================================================
// LOAD FINANCIALS
// OWNER ONLY
// =========================================================

void MaterialService::loadFinancials()
{
    QStringList ids;


    for (
        const QVariant &value :
        m_materials
    )
    {
        ids.append(
            QString::number(
                value
                    .toMap()
                    .value("id")
                    .toLongLong()
            )
        );
    }


    if (ids.isEmpty())
    {
        setLoading(false);

        return;
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/material_financials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "material_id,unit_price"
    );


    query.addQueryItem(
        "material_id",
        "in.("
        + ids.join(",")
        + ")"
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

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            QHash<qint64, double> prices;


            if (document.isArray())
            {
                for (
                    const QJsonValue &value :
                    document.array()
                )
                {
                    const QJsonObject object =
                        value.toObject();


                    if (
                        object
                            .value("unit_price")
                            .isNull()
                    )
                    {
                        continue;
                    }


                    prices.insert(
                        object
                            .value("material_id")
                            .toVariant()
                            .toLongLong(),

                        object
                            .value("unit_price")
                            .toDouble()
                    );
                }
            }


            QVariantList merged;


            for (
                const QVariant &value :
                m_materials
            )
            {
                QVariantMap material =
                    value.toMap();


                const qint64 id =
                    material
                        .value("id")
                        .toLongLong();


                if (prices.contains(id))
                {
                    const double unitPrice =
                        prices.value(id);


                    const double quantity =
                        material
                            .value("quantity")
                            .toDouble();


                    material["unitPrice"] =
                        QString::number(
                            unitPrice,
                            'f',
                            2
                        );


                    material["totalPrice"] =
                        QString::number(
                            quantity
                            * unitPrice,
                            'f',
                            2
                        );
                }


                merged.append(material);
            }


            m_materials =
                merged;


            reply->deleteLater();


            setLoading(false);

            emit materialsChanged();
        }
    );
}


// =========================================================
// UPSERT MATERIAL PRICE
// =========================================================

QNetworkReply *MaterialService::upsertMaterialPrice(
    qint64 materialId,
    const QJsonValue &price
)
{
    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/material_financials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "on_conflict",
        "material_id"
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


    request.setRawHeader(
        "Authorization",
        QByteArray("Bearer ")
        + m_authManager
              ->accessToken()
              .toUtf8()
    );


    request.setRawHeader(
        "Prefer",
        "resolution=merge-duplicates,return=minimal"
    );


    QJsonObject body;


    body["material_id"] =
        materialId;


    body["unit_price"] =
        price;


    return m_networkManager.post(
        request,
        QJsonDocument(body).toJson()
    );
}


// =========================================================
// CREATE
// =========================================================

void MaterialService::createMaterial(
    qint64 workOrderId,
    const QString &materialName,
    const QString &quantityText,
    const QString &unit,
    const QString &unitPriceText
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
        materialName.trimmed().isEmpty()
    )
    {
        setSaveErrorMessage(
            "Material måste anges."
        );

        return;
    }


    double quantity = 0.0;


    if (
        !parsePositiveNumber(
            quantityText,
            quantity
        )
    )
    {
        setSaveErrorMessage(
            "Antalet är ogiltigt."
        );

        return;
    }


    QJsonValue price;


    if (
        m_authManager->currentRole()
            == "owner" &&
        !parsePrice(
            unitPriceText,
            price
        )
    )
    {
        setSaveErrorMessage(
            "Priset är ogiltigt."
        );

        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["work_order_id"] =
        workOrderId;


    body["material"] =
        materialName.trimmed();


    body["quantity"] =
        quantity;


    body["unit"] =
        unit.trimmed().isEmpty()
        ? QJsonValue(
              QJsonValue::Null
          )
        : QJsonValue(
              unit.trimmed()
          );


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/materials"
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


    request.setRawHeader(
        "Prefer",
        "return=representation"
    );


    QNetworkReply *reply =
        m_networkManager.post(
            request,
            QJsonDocument(body).toJson()
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [
            this,
            reply,
            workOrderId,
            price,
            unitPriceText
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
                        "Kunde inte skapa materialraden."
                    );


                reply->deleteLater();

                setSaving(false);

                setSaveErrorMessage(message);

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

                setSaving(false);

                setSaveErrorMessage(
                    "Materialet skapades men inget ID returnerades."
                );

                return;
            }


            const qint64 materialId =
                document
                    .array()
                    .first()
                    .toObject()
                    .value("id")
                    .toVariant()
                    .toLongLong();


            reply->deleteLater();


            if (
                m_authManager->currentRole()
                    != "owner" ||
                unitPriceText
                    .trimmed()
                    .isEmpty()
            )
            {
                setSaving(false);

                emit materialCreated();

                loadMaterials(
                    workOrderId
                );

                return;
            }


            QNetworkReply *priceReply =
                upsertMaterialPrice(
                    materialId,
                    price
                );


            connect(
                priceReply,
                &QNetworkReply::finished,
                this,
                [
                    this,
                    priceReply,
                    workOrderId
                ]()
                {
                    const QByteArray priceData =
                        priceReply->readAll();


                    const int code =
                        priceReply->attribute(
                            QNetworkRequest::
                                HttpStatusCodeAttribute
                        ).toInt();


                    if (
                        priceReply->error()
                            != QNetworkReply::NoError ||
                        code < 200 ||
                        code >= 300
                    )
                    {
                        const QString message =
                            responseError(
                                priceData,
                                "Kunde inte spara materialpriset."
                            );


                        priceReply->deleteLater();

                        setSaving(false);

                        setSaveErrorMessage(
                            message
                        );

                        return;
                    }


                    priceReply->deleteLater();

                    setSaving(false);

                    setSaveErrorMessage("");

                    emit materialCreated();

                    loadMaterials(
                        workOrderId
                    );
                }
            );
        }
    );
}


// =========================================================
// UPDATE
// =========================================================

void MaterialService::updateMaterial(
    qint64 materialId,
    qint64 workOrderId,
    const QString &materialName,
    const QString &quantityText,
    const QString &unit,
    const QString &unitPriceText
)
{
    if (m_saving)
        return;


    if (
        materialId <= 0 ||
        workOrderId <= 0 ||
        materialName.trimmed().isEmpty()
    )
    {
        setSaveErrorMessage(
            "Ogiltig materialrad."
        );

        return;
    }


    double quantity = 0.0;


    if (
        !parsePositiveNumber(
            quantityText,
            quantity
        )
    )
    {
        setSaveErrorMessage(
            "Antalet är ogiltigt."
        );

        return;
    }


    QJsonValue price;


    if (
        m_authManager->currentRole()
            == "owner" &&
        !parsePrice(
            unitPriceText,
            price
        )
    )
    {
        setSaveErrorMessage(
            "Priset är ogiltigt."
        );

        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["material"] =
        materialName.trimmed();


    body["quantity"] =
        quantity;


    body["unit"] =
        unit.trimmed().isEmpty()
        ? QJsonValue(
              QJsonValue::Null
          )
        : QJsonValue(
              unit.trimmed()
          );


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/materials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "id",
        "eq."
        + QString::number(
            materialId
        )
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


    request.setRawHeader(
        "Authorization",
        QByteArray("Bearer ")
        + m_authManager
              ->accessToken()
              .toUtf8()
    );


    request.setRawHeader(
        "Prefer",
        "return=representation"
    );


    QNetworkReply *reply =
        m_networkManager.sendCustomRequest(
            request,
            "PATCH",
            QJsonDocument(body).toJson()
        );


    connect(
        reply,
        &QNetworkReply::finished,
        this,
        [
            this,
            reply,
            materialId,
            workOrderId,
            price
        ]()
        {
            const QByteArray data =
                reply->readAll();


            const int status =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                status < 200 ||
                status >= 300 ||
                !document.isArray() ||
                document.array().isEmpty()
            )
            {
                const QString message =
                    responseError(
                        data,
                        "Kunde inte uppdatera materialet."
                    );


                reply->deleteLater();

                setSaving(false);

                setSaveErrorMessage(message);

                return;
            }


            reply->deleteLater();


            if (
                m_authManager->currentRole()
                    != "owner"
            )
            {
                setSaving(false);

                emit materialUpdated();

                loadMaterials(
                    workOrderId
                );

                return;
            }


            QNetworkReply *priceReply =
                upsertMaterialPrice(
                    materialId,
                    price
                );


            connect(
                priceReply,
                &QNetworkReply::finished,
                this,
                [
                    this,
                    priceReply,
                    workOrderId
                ]()
                {
                    const QByteArray data =
                        priceReply->readAll();


                    const int status =
                        priceReply->attribute(
                            QNetworkRequest::
                                HttpStatusCodeAttribute
                        ).toInt();


                    if (
                        priceReply->error()
                            != QNetworkReply::NoError ||
                        status < 200 ||
                        status >= 300
                    )
                    {
                        const QString message =
                            responseError(
                                data,
                                "Materialet uppdaterades men priset kunde inte sparas."
                            );


                        priceReply->deleteLater();

                        setSaving(false);

                        setSaveErrorMessage(message);

                        return;
                    }


                    priceReply->deleteLater();

                    setSaving(false);

                    setSaveErrorMessage("");

                    emit materialUpdated();

                    loadMaterials(
                        workOrderId
                    );
                }
            );
        }
    );
}