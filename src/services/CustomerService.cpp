#include "CustomerService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonValue>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QVariantMap>


namespace
{

QJsonValue nullableText(
    const QString &text
)
{
    const QString value =
        text.trimmed();


    if (value.isEmpty())
    {
        return QJsonValue(
            QJsonValue::Null
        );
    }


    return QJsonValue(value);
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
    {
        message =
            object
                .value("details")
                .toString();
    }


    if (message.isEmpty())
        message = fallback;


    return message;
}

}


// =========================================================
// CONSTRUCTOR
// =========================================================

CustomerService::CustomerService(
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

QVariantList CustomerService::customers() const
{
    return m_customers;
}


QVariantList CustomerService::customerWorkOrders() const
{
    return m_customerWorkOrders;
}


bool CustomerService::loading() const
{
    return m_loading;
}


bool CustomerService::workOrdersLoading() const
{
    return m_workOrdersLoading;
}


bool CustomerService::saving() const
{
    return m_saving;
}


QString CustomerService::errorMessage() const
{
    return m_errorMessage;
}


QString CustomerService::saveErrorMessage() const
{
    return m_saveErrorMessage;
}


// =========================================================
// SETTERS
// =========================================================

void CustomerService::setLoading(
    bool loading
)
{
    if (m_loading == loading)
        return;


    m_loading = loading;

    emit loadingChanged();
}


void CustomerService::setWorkOrdersLoading(
    bool loading
)
{
    if (m_workOrdersLoading == loading)
        return;


    m_workOrdersLoading =
        loading;

    emit workOrdersLoadingChanged();
}


void CustomerService::setSaving(
    bool saving
)
{
    if (m_saving == saving)
        return;


    m_saving = saving;

    emit savingChanged();
}


void CustomerService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;


    m_errorMessage = message;

    emit errorMessageChanged();
}


void CustomerService::setSaveErrorMessage(
    const QString &message
)
{
    if (m_saveErrorMessage == message)
        return;


    m_saveErrorMessage = message;

    emit saveErrorMessageChanged();
}


// =========================================================
// CLEAR SAVE ERROR
// =========================================================

void CustomerService::clearSaveErrorMessage()
{
    setSaveErrorMessage("");
}


// =========================================================
// LOAD CUSTOMERS
// =========================================================

void CustomerService::loadCustomers()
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


    setLoading(true);

    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/customers"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "name,"
        "contact_person,"
        "phone,"
        "email,"
        "address"
    );


    query.addQueryItem(
        "order",
        "name.asc"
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
                        "Kunde inte hämta kunder."
                    );


                reply->deleteLater();


                setLoading(false);

                setErrorMessage(
                    message
                );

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


            QVariantList customers;


            for (
                const QJsonValue &value :
                document.array()
            )
            {
                const QJsonObject object =
                    value.toObject();


                QVariantMap customer;


                customer["id"] =
                    object
                        .value("id")
                        .toVariant();


                customer["name"] =
                    object
                        .value("name")
                        .toString();


                customer["contactPerson"] =
                    object
                        .value("contact_person")
                        .toString();


                customer["phone"] =
                    object
                        .value("phone")
                        .toString();


                customer["email"] =
                    object
                        .value("email")
                        .toString();


                customer["address"] =
                    object
                        .value("address")
                        .toString();


                customers.append(
                    customer
                );
            }


            m_customers =
                customers;


            reply->deleteLater();


            setLoading(false);

            setErrorMessage("");


            emit customersChanged();
        }
    );
}


// =========================================================
// CLEAR CUSTOMER WORK ORDERS
// =========================================================

void CustomerService::clearCustomerWorkOrders()
{
    m_customerWorkOrders.clear();

    emit customerWorkOrdersChanged();
}


// =========================================================
// LOAD CUSTOMER WORK ORDERS
// =========================================================

void CustomerService::loadCustomerWorkOrders(
    qint64 customerId
)
{
    clearCustomerWorkOrders();


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    if (customerId <= 0)
        return;


    setWorkOrdersLoading(true);


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/work_orders"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "customer_id,"
        "responsible_employee_id,"
        "project_name,"
        "address,"
        "description,"
        "start_date,"
        "end_date,"
        "status,"
        "customer:customers(name),"
        "responsible:employees(name)"
    );


    query.addQueryItem(
        "customer_id",
        "eq."
        + QString::number(
            customerId
        )
    );


    query.addQueryItem(
        "order",
        "id.desc"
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


                setWorkOrdersLoading(
                    false
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (!document.isArray())
            {
                reply->deleteLater();


                setWorkOrdersLoading(
                    false
                );

                return;
            }


            QVariantList workOrders;


            for (
                const QJsonValue &value :
                document.array()
            )
            {
                const QJsonObject object =
                    value.toObject();


                const QJsonObject customer =
                    object
                        .value("customer")
                        .toObject();


                const QJsonObject responsible =
                    object
                        .value("responsible")
                        .toObject();


                QVariantMap workOrder;


                workOrder["id"] =
                    object
                        .value("id")
                        .toVariant();


                workOrder["customerId"] =
                    object
                        .value("customer_id")
                        .toVariant();


                workOrder["responsibleEmployeeId"] =
                    object
                        .value(
                            "responsible_employee_id"
                        )
                        .toVariant();


                workOrder["projectName"] =
                    object
                        .value("project_name")
                        .toString();


                workOrder["address"] =
                    object
                        .value("address")
                        .toString();


                workOrder["description"] =
                    object
                        .value("description")
                        .toString();


                workOrder["startDate"] =
                    object
                        .value("start_date")
                        .toString();


                workOrder["endDate"] =
                    object
                        .value("end_date")
                        .toString();


                workOrder["status"] =
                    object
                        .value("status")
                        .toString();


                workOrder["customerName"] =
                    customer
                        .value("name")
                        .toString();


                workOrder["responsibleName"] =
                    responsible
                        .value("name")
                        .toString();


                workOrders.append(
                    workOrder
                );
            }


            m_customerWorkOrders =
                workOrders;


            reply->deleteLater();


            setWorkOrdersLoading(
                false
            );


            emit customerWorkOrdersChanged();
        }
    );
}


// =========================================================
// CREATE CUSTOMER
// =========================================================

void CustomerService::createCustomer(
    const QString &name,
    const QString &contactPerson,
    const QString &phone,
    const QString &email,
    const QString &address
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
        m_authManager->currentRole()
        != "owner"
    )
    {
        setSaveErrorMessage(
            "Endast owner får skapa kunder."
        );

        return;
    }


    if (name.trimmed().isEmpty())
    {
        setSaveErrorMessage(
            "Kundnamn måste anges."
        );

        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["name"] =
        name.trimmed();


    body["contact_person"] =
        nullableText(
            contactPerson
        );


    body["phone"] =
        nullableText(
            phone
        );


    body["email"] =
        nullableText(
            email
        );


    body["address"] =
        nullableText(
            address
        );


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/customers"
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
                        "Kunde inte skapa kunden."
                    );


                reply->deleteLater();


                setSaving(false);

                setSaveErrorMessage(
                    message
                );

                return;
            }


            reply->deleteLater();


            setSaving(false);

            setSaveErrorMessage("");


            emit customerCreated();


            loadCustomers();
        }
    );
}


// =========================================================
// UPDATE CUSTOMER
// =========================================================

void CustomerService::updateCustomer(
    qint64 customerId,
    const QString &name,
    const QString &contactPerson,
    const QString &phone,
    const QString &email,
    const QString &address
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
        m_authManager->currentRole()
        != "owner"
    )
    {
        setSaveErrorMessage(
            "Endast owner får redigera kunder."
        );

        return;
    }


    if (customerId <= 0)
    {
        setSaveErrorMessage(
            "Ogiltigt kund-ID."
        );

        return;
    }


    if (name.trimmed().isEmpty())
    {
        setSaveErrorMessage(
            "Kundnamn måste anges."
        );

        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["name"] =
        name.trimmed();


    body["contact_person"] =
        nullableText(
            contactPerson
        );


    body["phone"] =
        nullableText(
            phone
        );


    body["email"] =
        nullableText(
            email
        );


    body["address"] =
        nullableText(
            address
        );


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/customers"
    );


    QUrlQuery query;


    query.addQueryItem(
        "id",
        "eq."
        + QString::number(
            customerId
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
                        "Kunde inte uppdatera kunden."
                    );


                reply->deleteLater();


                setSaving(false);

                setSaveErrorMessage(
                    message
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


                setSaving(false);

                setSaveErrorMessage(
                    "Kunden kunde inte uppdateras."
                );

                return;
            }


            reply->deleteLater();


            setSaving(false);

            setSaveErrorMessage("");


            emit customerUpdated();


            loadCustomers();
        }
    );
}