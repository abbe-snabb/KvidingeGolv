#include "WorkOrderService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>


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


// ---------------------------------------------------------
// Om användaren skriver:
//
// 10000
// 10000.50
// 10000,50
//
// blir det ett JSON-number.
//
// Tom text blir NULL.
// ---------------------------------------------------------

bool parseQuoteAmount(
    const QString &text,
    QJsonValue &result,
    QString &errorMessage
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


    if (!ok)
    {
        errorMessage =
            "Offertbeloppet är ogiltigt.";

        return false;
    }


    result = number;

    return true;
}


// ---------------------------------------------------------
// Försök plocka ut Supabases/PostgRESTs riktiga fel.
// ---------------------------------------------------------

QString responseErrorMessage(
    const QByteArray &data,
    const QString &fallback
)
{
    const QJsonDocument document =
        QJsonDocument::fromJson(data);


    if (!document.isObject())
    {
        return fallback;
    }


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
    {
        message = fallback;
    }


    return message;
}

}


// =========================================================
// CONSTRUCTOR
// =========================================================

WorkOrderService::WorkOrderService(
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

QVariantList WorkOrderService::workOrders() const
{
    return m_workOrders;
}


QVariantList WorkOrderService::customers() const
{
    return m_customers;
}


QVariantList WorkOrderService::employees() const
{
    return m_employees;
}


bool WorkOrderService::loading() const
{
    return m_loading;
}


bool WorkOrderService::saving() const
{
    return m_saving;
}


bool WorkOrderService::updating() const
{
    return m_updating;
}


QString WorkOrderService::errorMessage() const
{
    return m_errorMessage;
}


QString WorkOrderService::createErrorMessage() const
{
    return m_createErrorMessage;
}


QString WorkOrderService::updateErrorMessage() const
{
    return m_updateErrorMessage;
}


QString WorkOrderService::selectedQuoteAmount() const
{
    return m_selectedQuoteAmount;
}


QString WorkOrderService::selectedTotalCost() const
{
    return m_selectedTotalCost;
}


bool WorkOrderService::financialsLoading() const
{
    return m_financialsLoading;
}


// =========================================================
// SETTERS
// =========================================================

void WorkOrderService::setLoading(
    bool loading
)
{
    if (m_loading == loading)
        return;

    m_loading = loading;

    emit loadingChanged();
}


void WorkOrderService::setSaving(
    bool saving
)
{
    if (m_saving == saving)
        return;

    m_saving = saving;

    emit savingChanged();
}


void WorkOrderService::setUpdating(
    bool updating
)
{
    if (m_updating == updating)
        return;

    m_updating = updating;

    emit updatingChanged();
}


void WorkOrderService::setFinancialsLoading(
    bool loading
)
{
    if (m_financialsLoading == loading)
        return;

    m_financialsLoading = loading;

    emit financialsLoadingChanged();
}


void WorkOrderService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;

    m_errorMessage = message;

    emit errorMessageChanged();
}


void WorkOrderService::setCreateErrorMessage(
    const QString &message
)
{
    if (m_createErrorMessage == message)
        return;

    m_createErrorMessage = message;

    emit createErrorMessageChanged();
}


void WorkOrderService::setUpdateErrorMessage(
    const QString &message
)
{
    if (m_updateErrorMessage == message)
        return;

    m_updateErrorMessage = message;

    emit updateErrorMessageChanged();
}


// =========================================================
// LOAD WORK ORDERS
// =========================================================

void WorkOrderService::loadWorkOrders()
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
        + "/rest/v1/work_orders"
    );


    QUrlQuery query;


    // OBS:
    //
    // quote_amount finns INTE längre här.
    // Det ligger i work_order_financials.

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
        m_networkManager.get(request);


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


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                const QString message =
                    responseErrorMessage(
                        responseData,
                        "Kunde inte hämta arbetsordrar."
                    );


                reply->deleteLater();

                setLoading(false);

                setErrorMessage(message);

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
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


            QVariantList workOrders;


            const QJsonArray array =
                document.array();


            for (
                const QJsonValue &value :
                array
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


            m_workOrders =
                workOrders;


            reply->deleteLater();

            setLoading(false);

            setErrorMessage("");

            emit workOrdersChanged();
        }
    );
}


// =========================================================
// REFERENCE DATA
// =========================================================

void WorkOrderService::loadReferenceData()
{
    loadCustomers();

    loadEmployees();
}


// =========================================================
// LOAD CUSTOMERS
// =========================================================

void WorkOrderService::loadCustomers()
{
    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/customers"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,name"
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
        m_networkManager.get(request);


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


            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                reply->deleteLater();

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );


            if (!document.isArray())
            {
                reply->deleteLater();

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


                customers.append(
                    customer
                );
            }


            m_customers =
                customers;


            reply->deleteLater();

            emit customersChanged();
        }
    );
}


// =========================================================
// LOAD EMPLOYEES
// =========================================================

void WorkOrderService::loadEmployees()
{
    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/employees"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,name,email,job_title"
    );


    // =====================================================
    // VISA ENDAST AKTIV PERSONAL
    // =====================================================

    query.addQueryItem(
        "active",
        "eq.true"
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
                reply->deleteLater();

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    data
                );


            if (!document.isArray())
            {
                reply->deleteLater();

                return;
            }


            QVariantList employees;


            for (
                const QJsonValue &value :
                document.array()
            )
            {
                const QJsonObject object =
                    value.toObject();


                QVariantMap employee;


                employee["id"] =
                    object
                        .value("id")
                        .toVariant();


                employee["name"] =
                    object
                        .value("name")
                        .toString();


                employee["email"] =
                    object
                        .value("email")
                        .toString();


                employee["jobTitle"] =
                    object
                        .value("job_title")
                        .toString();


                employees.append(
                    employee
                );
            }


            m_employees =
                employees;


            reply->deleteLater();


            emit employeesChanged();
        }
    );
}


// =========================================================
// UPSERT QUOTE AMOUNT
//
// POST work_order_financials
//
// Om raden inte finns:
// INSERT
//
// Om work_order_id redan finns:
// UPDATE quote_amount
//
// total_cost lämnas HELT orörd.
// =========================================================

QNetworkReply *WorkOrderService::upsertQuoteAmount(
    qint64 workOrderId,
    const QJsonValue &quoteAmount
)
{
    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/work_order_financials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "on_conflict",
        "work_order_id"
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


    // UPSERT:
    //
    // finns work_order_id -> uppdatera
    // finns inte             -> skapa

    request.setRawHeader(
        "Prefer",
        "resolution=merge-duplicates,return=minimal"
    );


    QJsonObject body;


    body["work_order_id"] =
        workOrderId;


    body["quote_amount"] =
        quoteAmount;


    return m_networkManager.post(
        request,
        QJsonDocument(body).toJson()
    );
}


// =========================================================
// CREATE WORK ORDER
// =========================================================

void WorkOrderService::createWorkOrder(
    qint64 customerId,
    const QString &projectName,
    const QString &address,
    const QString &description,
    const QString &startDate,
    const QString &endDate,
    const QString &status,
    qint64 responsibleEmployeeId,
    const QString &quoteAmount
)
{
    if (m_saving)
        return;


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setCreateErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }


    if (
        customerId <= 0 ||
        projectName.trimmed().isEmpty()
    )
    {
        setCreateErrorMessage(
            "Kund och projektnamn måste anges."
        );

        return;
    }


    QJsonValue quoteValue;

    QString quoteError;


    if (
        !parseQuoteAmount(
            quoteAmount,
            quoteValue,
            quoteError
        )
    )
    {
        setCreateErrorMessage(
            quoteError
        );

        return;
    }


    setSaving(true);

    setCreateErrorMessage("");


    // -----------------------------------------------------
    // WORK ORDER BODY
    //
    // OBS:
    // quote_amount skickas INTE hit.
    // -----------------------------------------------------

    QJsonObject body;


    body["customer_id"] =
        customerId;


    body["project_name"] =
        projectName.trimmed();


    body["address"] =
        nullableText(address);


    body["description"] =
        nullableText(description);


    body["start_date"] =
        nullableText(startDate);


    body["end_date"] =
        nullableText(endDate);


    body["status"] =
        status.trimmed().isEmpty()
        ? "Planerad"
        : status.trimmed();


    if (responsibleEmployeeId > 0)
    {
        body["responsible_employee_id"] =
            responsibleEmployeeId;
    }
    else
    {
        body["responsible_employee_id"] =
            QJsonValue(
                QJsonValue::Null
            );
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/work_orders"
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


    // Vi behöver få tillbaka ID:t på arbetsordern.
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
        [this, reply, quoteValue, quoteAmount]()
        {
            const QByteArray responseData =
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
                    responseErrorMessage(
                        responseData,
                        "Kunde inte skapa arbetsordern."
                    );


                reply->deleteLater();

                setSaving(false);

                setCreateErrorMessage(
                    message
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );


            if (
                !document.isArray() ||
                document.array().isEmpty()
            )
            {
                reply->deleteLater();

                setSaving(false);

                setCreateErrorMessage(
                    "Arbetsordern skapades men servern returnerade inget ID."
                );

                return;
            }


            const QJsonObject created =
                document.array()
                    .first()
                    .toObject();


            const qint64 workOrderId =
                created
                    .value("id")
                    .toVariant()
                    .toLongLong();


            reply->deleteLater();


            if (workOrderId <= 0)
            {
                setSaving(false);

                setCreateErrorMessage(
                    "Ogiltigt arbetsorder-ID returnerades."
                );

                return;
            }


            // -------------------------------------------------
            // Om ingen offert angavs behöver vi inte skapa
            // financials-raden ännu.
            // -------------------------------------------------

            if (quoteAmount.trimmed().isEmpty())
            {
                setSaving(false);

                setCreateErrorMessage("");

                emit workOrderCreated();

                loadWorkOrders();

                return;
            }


            // -------------------------------------------------
            // Spara quote_amount separat.
            // -------------------------------------------------

            QNetworkReply *financialReply =
                upsertQuoteAmount(
                    workOrderId,
                    quoteValue
                );


            connect(
                financialReply,
                &QNetworkReply::finished,
                this,
                [this, financialReply]()
                {
                    const QByteArray data =
                        financialReply->readAll();


                    const int code =
                        financialReply->attribute(
                            QNetworkRequest::
                                HttpStatusCodeAttribute
                        ).toInt();


                    if (
                        financialReply->error()
                            != QNetworkReply::NoError ||
                        code < 200 ||
                        code >= 300
                    )
                    {
                        const QString message =
                            responseErrorMessage(
                                data,
                                "Kunde inte spara offertbeloppet."
                            );


                        financialReply
                            ->deleteLater();


                        setSaving(false);


                        setCreateErrorMessage(
                            "Arbetsordern skapades, men "
                            "offertbeloppet kunde inte sparas: "
                            + message
                        );


                        loadWorkOrders();

                        return;
                    }


                    financialReply
                        ->deleteLater();


                    setSaving(false);

                    setCreateErrorMessage("");


                    emit workOrderCreated();


                    loadWorkOrders();
                }
            );
        }
    );
}


// =========================================================
// UPDATE WORK ORDER
// =========================================================

void WorkOrderService::updateWorkOrder(
    qint64 workOrderId,
    qint64 customerId,
    const QString &projectName,
    const QString &address,
    const QString &description,
    const QString &startDate,
    const QString &endDate,
    const QString &status,
    qint64 responsibleEmployeeId,
    const QString &quoteAmount
)
{
    if (m_updating)
        return;


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setUpdateErrorMessage(
            "Ingen giltig användarsession."
        );

        return;
    }


    if (
        workOrderId <= 0 ||
        customerId <= 0 ||
        projectName.trimmed().isEmpty()
    )
    {
        setUpdateErrorMessage(
            "Kund och projektnamn måste anges."
        );

        return;
    }


    // -----------------------------------------------------
    // Läs offertbeloppet INNAN vi uppdaterar någonting.
    // -----------------------------------------------------

    QJsonValue quoteValue;

    QString quoteError;


    if (
        !parseQuoteAmount(
            quoteAmount,
            quoteValue,
            quoteError
        )
    )
    {
        setUpdateErrorMessage(
            quoteError
        );

        return;
    }


    setUpdating(true);

    setUpdateErrorMessage("");


    // -----------------------------------------------------
    // Vanliga arbetsorderfält.
    //
    // quote_amount finns INTE här.
    // -----------------------------------------------------

    QJsonObject body;


    body["customer_id"] =
        customerId;


    body["project_name"] =
        projectName.trimmed();


    body["address"] =
        nullableText(address);


    body["description"] =
        nullableText(description);


    body["start_date"] =
        nullableText(startDate);


    body["end_date"] =
        nullableText(endDate);


    body["status"] =
        status.trimmed().isEmpty()
        ? "Planerad"
        : status.trimmed();


    if (responsibleEmployeeId > 0)
    {
        body["responsible_employee_id"] =
            responsibleEmployeeId;
    }
    else
    {
        body["responsible_employee_id"] =
            QJsonValue(
                QJsonValue::Null
            );
    }


    // -----------------------------------------------------
    // PATCH WORK ORDER
    // -----------------------------------------------------

    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/work_orders"
    );


    QUrlQuery query;


    query.addQueryItem(
        "id",
        "eq." + QString::number(
            workOrderId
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


    // Vi vill kontrollera att en rad faktiskt träffades.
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
            workOrderId,
            quoteValue
        ]()
        {
            const QByteArray responseData =
                reply->readAll();


            const int statusCode =
                reply->attribute(
                    QNetworkRequest::
                        HttpStatusCodeAttribute
                ).toInt();


            // -------------------------------------------------
            // Work-order UPDATE failed
            // -------------------------------------------------

            if (
                reply->error()
                    != QNetworkReply::NoError ||
                statusCode < 200 ||
                statusCode >= 300
            )
            {
                const QString message =
                    responseErrorMessage(
                        responseData,
                        "Kunde inte uppdatera arbetsordern."
                    );


                reply->deleteLater();

                setUpdating(false);

                setUpdateErrorMessage(
                    message
                );

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );


            // -------------------------------------------------
            // RLS kan exempelvis göra att 0 rader träffas.
            // -------------------------------------------------

            if (
                !document.isArray() ||
                document.array().isEmpty()
            )
            {
                reply->deleteLater();

                setUpdating(false);

                setUpdateErrorMessage(
                    "Arbetsordern kunde inte uppdateras. "
                    "Ingen databasrad ändrades."
                );

                return;
            }


            reply->deleteLater();


            // -------------------------------------------------
            // NU uppdaterar vi quote_amount i
            // work_order_financials.
            //
            // Även NULL skickas så att man kan RADERA
            // ett gammalt offertbelopp genom att tömma fältet.
            // -------------------------------------------------

            QNetworkReply *financialReply =
                upsertQuoteAmount(
                    workOrderId,
                    quoteValue
                );


            connect(
                financialReply,
                &QNetworkReply::finished,
                this,
                [this, financialReply]()
                {
                    const QByteArray data =
                        financialReply->readAll();


                    const int code =
                        financialReply->attribute(
                            QNetworkRequest::
                                HttpStatusCodeAttribute
                        ).toInt();


                    if (
                        financialReply->error()
                            != QNetworkReply::NoError ||
                        code < 200 ||
                        code >= 300
                    )
                    {
                        const QString message =
                            responseErrorMessage(
                                data,
                                "Kunde inte spara offertbeloppet."
                            );


                        financialReply
                            ->deleteLater();


                        setUpdating(false);


                        setUpdateErrorMessage(
                            "Arbetsorderns vanliga uppgifter sparades, "
                            "men offertbeloppet kunde inte sparas: "
                            + message
                        );


                        loadWorkOrders();

                        return;
                    }


                    financialReply
                        ->deleteLater();


                    setUpdating(false);

                    setUpdateErrorMessage("");


                    emit workOrderUpdated();


                    loadWorkOrders();
                }
            );
        }
    );
}


// =========================================================
// CLEAR FINANCIALS
// =========================================================

void WorkOrderService::clearWorkOrderFinancials()
{
    m_selectedQuoteAmount.clear();

    m_selectedTotalCost.clear();


    emit selectedFinancialsChanged();
}


// =========================================================
// LOAD FINANCIALS
//
// Denna request görs BARA för owner.
//
// RLS i Supabase är fortfarande den riktiga
// säkerhetsmekanismen.
// =========================================================

void WorkOrderService::loadWorkOrderFinancials(
    qint64 workOrderId
)
{
    clearWorkOrderFinancials();


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    if (
        m_authManager->currentRole()
        != "owner"
    )
    {
        return;
    }


    if (workOrderId <= 0)
        return;


    setFinancialsLoading(true);


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/work_order_financials"
    );


    QUrlQuery query;


    query.addQueryItem(
        "work_order_id",
        "eq." + QString::number(
            workOrderId
        )
    );


    query.addQueryItem(
        "select",
        "quote_amount,total_cost"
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
            const QByteArray responseData =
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

                setFinancialsLoading(false);

                return;
            }


            const QJsonDocument document =
                QJsonDocument::fromJson(
                    responseData
                );


            if (
                document.isArray() &&
                !document.array().isEmpty()
            )
            {
                const QJsonObject object =
                    document.array()
                        .first()
                        .toObject();


                const QJsonValue quote =
                    object.value(
                        "quote_amount"
                    );


                const QJsonValue totalCost =
                    object.value(
                        "total_cost"
                    );


                if (
                    !quote.isNull() &&
                    !quote.isUndefined()
                )
                {
                    m_selectedQuoteAmount =
                        QString::number(
                            quote.toDouble(),
                            'f',
                            2
                        );
                }


                if (
                    !totalCost.isNull() &&
                    !totalCost.isUndefined()
                )
                {
                    m_selectedTotalCost =
                        QString::number(
                            totalCost.toDouble(),
                            'f',
                            2
                        );
                }
            }


            reply->deleteLater();

            setFinancialsLoading(false);


            emit selectedFinancialsChanged();
        }
    );
}