#include "TimeReportService.h"

#include "../auth/AuthManager.h"
#include "../config/SupabaseConfig.h"

#include <QDate>
#include <QTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QUrl>
#include <QUrlQuery>
#include <QVariantMap>


namespace
{

QString cleanTime(
    const QString &value
)
{
    if (value.length() >= 5)
        return value.left(5);

    return value;
}


QString formatWorkedMinutes(
    int minutes
)
{
    if (minutes <= 0)
        return "0 min";


    const int hours =
        minutes / 60;

    const int remaining =
        minutes % 60;


    if (
        hours > 0 &&
        remaining > 0
    )
    {
        return QString::number(hours)
            + " h "
            + QString::number(remaining)
            + " min";
    }


    if (hours > 0)
    {
        return QString::number(hours)
            + " h";
    }


    return QString::number(remaining)
        + " min";
}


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
        message = fallback;


    return message;
}

}


// =========================================================
// CONSTRUCTOR
// =========================================================

TimeReportService::TimeReportService(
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

QVariantList TimeReportService::timeReports() const
{
    return m_timeReports;
}


bool TimeReportService::loading() const
{
    return m_loading;
}


bool TimeReportService::saving() const
{
    return m_saving;
}


QString TimeReportService::errorMessage() const
{
    return m_errorMessage;
}


QString TimeReportService::saveErrorMessage() const
{
    return m_saveErrorMessage;
}


// =========================================================
// SETTERS
// =========================================================

void TimeReportService::setLoading(
    bool loading
)
{
    if (m_loading == loading)
        return;

    m_loading = loading;

    emit loadingChanged();
}


void TimeReportService::setSaving(
    bool saving
)
{
    if (m_saving == saving)
        return;

    m_saving = saving;

    emit savingChanged();
}


void TimeReportService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;

    m_errorMessage = message;

    emit errorMessageChanged();
}


void TimeReportService::setSaveErrorMessage(
    const QString &message
)
{
    if (m_saveErrorMessage == message)
        return;

    m_saveErrorMessage = message;

    emit saveErrorMessageChanged();
}


// =========================================================
// VALIDATION
// =========================================================

bool TimeReportService::validateInput(
    qint64 employeeId,
    qint64 workOrderId,
    const QString &date,
    const QString &startTime,
    const QString &endTime,
    int breakMinutes
)
{
    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        setSaveErrorMessage(
            "Ingen giltig användarsession."
        );

        return false;
    }


    if (
        employeeId <= 0 ||
        employeeId !=
            m_authManager->currentEmployeeId()
    )
    {
        setSaveErrorMessage(
            "Du kan bara rapportera din egen tid."
        );

        return false;
    }


    if (workOrderId <= 0)
    {
        setSaveErrorMessage(
            "Välj en arbetsorder."
        );

        return false;
    }


    const QDate parsedDate =
        QDate::fromString(
            date.trimmed(),
            Qt::ISODate
        );


    if (!parsedDate.isValid())
    {
        setSaveErrorMessage(
            "Datumet är ogiltigt. Använd YYYY-MM-DD."
        );

        return false;
    }


    const QTime start =
        QTime::fromString(
            startTime.trimmed(),
            "HH:mm"
        );


    const QTime end =
        QTime::fromString(
            endTime.trimmed(),
            "HH:mm"
        );


    if (
        !start.isValid() ||
        !end.isValid()
    )
    {
        setSaveErrorMessage(
            "Start- eller sluttiden är ogiltig. Använd HH:mm."
        );

        return false;
    }


    if (end <= start)
    {
        setSaveErrorMessage(
            "Sluttiden måste vara senare än starttiden."
        );

        return false;
    }


    if (breakMinutes < 0)
    {
        setSaveErrorMessage(
            "Rasten kan inte vara negativ."
        );

        return false;
    }


    const int totalMinutes =
        start.secsTo(end) / 60;


    if (breakMinutes >= totalMinutes)
    {
        setSaveErrorMessage(
            "Rasten kan inte vara lika lång eller längre än arbetspasset."
        );

        return false;
    }


    return true;
}


// =========================================================
// LOAD TIME REPORTS
// =========================================================

void TimeReportService::loadTimeReports(
    qint64 employeeId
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


    if (employeeId <= 0)
    {
        setErrorMessage(
            "Ogiltigt personal-ID."
        );

        return;
    }


    setLoading(true);

    setErrorMessage("");


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/time_reports"
    );


    QUrlQuery query;


    query.addQueryItem(
        "select",
        "id,"
        "employee_id,"
        "work_order_id,"
        "work_date,"
        "start_time,"
        "end_time,"
        "break_minutes,"
        "worked_minutes,"
        "comment,"
        "work_order:work_orders(project_name,address)"
    );


    query.addQueryItem(
        "employee_id",
        "eq." + QString::number(
            employeeId
        )
    );


    query.addQueryItem(
        "order",
        "work_date.desc,start_time.desc"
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
                        "Kunde inte hämta tidrapporter."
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


            QVariantList reports;


            for (
                const QJsonValue &value :
                document.array()
            )
            {
                const QJsonObject object =
                    value.toObject();


                const QJsonObject workOrder =
                    object
                        .value("work_order")
                        .toObject();


                QVariantMap report;


                const int workedMinutes =
                    object
                        .value("worked_minutes")
                        .toInt();


                report["id"] =
                    object
                        .value("id")
                        .toVariant();


                report["employeeId"] =
                    object
                        .value("employee_id")
                        .toVariant();


                report["workOrderId"] =
                    object
                        .value("work_order_id")
                        .toVariant();


                report["date"] =
                    object
                        .value("work_date")
                        .toString();


                report["startTime"] =
                    cleanTime(
                        object
                            .value("start_time")
                            .toString()
                    );


                report["endTime"] =
                    cleanTime(
                        object
                            .value("end_time")
                            .toString()
                    );


                report["breakMinutes"] =
                    object
                        .value("break_minutes")
                        .toInt();


                report["workedMinutes"] =
                    workedMinutes;


                report["workedTimeText"] =
                    formatWorkedMinutes(
                        workedMinutes
                    );


                report["comment"] =
                    object
                        .value("comment")
                        .toString();


                report["projectName"] =
                    workOrder
                        .value("project_name")
                        .toString();


                report["address"] =
                    workOrder
                        .value("address")
                        .toString();


                reports.append(
                    report
                );
            }


            m_timeReports =
                reports;


            reply->deleteLater();


            setLoading(false);

            setErrorMessage("");


            emit timeReportsChanged();
        }
    );
}


// =========================================================
// CREATE
// =========================================================

void TimeReportService::createTimeReport(
    qint64 employeeId,
    qint64 workOrderId,
    const QString &date,
    const QString &startTime,
    const QString &endTime,
    int breakMinutes,
    const QString &comment
)
{
    if (m_saving)
        return;


    if (
        !validateInput(
            employeeId,
            workOrderId,
            date,
            startTime,
            endTime,
            breakMinutes
        )
    )
    {
        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["employee_id"] =
        employeeId;


    body["work_order_id"] =
        workOrderId;


    body["work_date"] =
        date.trimmed();


    body["start_time"] =
        startTime.trimmed()
        + ":00";


    body["end_time"] =
        endTime.trimmed()
        + ":00";


    body["break_minutes"] =
        breakMinutes;


    if (comment.trimmed().isEmpty())
    {
        body["comment"] =
            QJsonValue(
                QJsonValue::Null
            );
    }
    else
    {
        body["comment"] =
            comment.trimmed();
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/time_reports"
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
        "return=minimal"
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
        [this, reply, employeeId]()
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
                        "Kunde inte skapa tidrapporten."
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


            emit timeReportCreated();


            loadTimeReports(
                employeeId
            );
        }
    );
}


// =========================================================
// UPDATE
// =========================================================

void TimeReportService::updateTimeReport(
    qint64 reportId,
    qint64 employeeId,
    qint64 workOrderId,
    const QString &date,
    const QString &startTime,
    const QString &endTime,
    int breakMinutes,
    const QString &comment
)
{
    if (m_saving)
        return;


    if (reportId <= 0)
    {
        setSaveErrorMessage(
            "Ogiltigt tidrapport-ID."
        );

        return;
    }


    if (
        !validateInput(
            employeeId,
            workOrderId,
            date,
            startTime,
            endTime,
            breakMinutes
        )
    )
    {
        return;
    }


    setSaving(true);

    setSaveErrorMessage("");


    QJsonObject body;


    body["work_order_id"] =
        workOrderId;


    body["work_date"] =
        date.trimmed();


    body["start_time"] =
        startTime.trimmed()
        + ":00";


    body["end_time"] =
        endTime.trimmed()
        + ":00";


    body["break_minutes"] =
        breakMinutes;


    if (comment.trimmed().isEmpty())
    {
        body["comment"] =
            QJsonValue(
                QJsonValue::Null
            );
    }
    else
    {
        body["comment"] =
            comment.trimmed();
    }


    QUrl url(
        QString::fromUtf8(
            SupabaseConfig::Url
        )
        + "/rest/v1/time_reports"
    );


    QUrlQuery query;


    query.addQueryItem(
        "id",
        "eq." + QString::number(
            reportId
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
        [this, reply, employeeId]()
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
                        "Kunde inte uppdatera tidrapporten."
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
                    "Tidrapporten kunde inte uppdateras."
                );

                return;
            }


            reply->deleteLater();


            setSaving(false);

            setSaveErrorMessage("");


            emit timeReportUpdated();


            loadTimeReports(
                employeeId
            );
        }
    );
}