#include "WorkOrderTimeReportService.h"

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


namespace
{

QString cleanTime(
    const QString &value
)
{
    return value.length() >= 5
        ? value.left(5)
        : value;
}


QString workedTimeText(
    int minutes
)
{
    const int hours =
        minutes / 60;

    const int remainder =
        minutes % 60;


    if (
        hours > 0 &&
        remainder > 0
    )
    {
        return QString::number(hours)
            + " h "
            + QString::number(remainder)
            + " min";
    }


    if (hours > 0)
        return QString::number(hours) + " h";


    return QString::number(remainder)
        + " min";
}

}


WorkOrderTimeReportService::
WorkOrderTimeReportService(
    AuthManager *authManager,
    QObject *parent
)
    : QObject(parent),
      m_authManager(authManager)
{
}


QVariantList
WorkOrderTimeReportService::reports() const
{
    return m_reports;
}


bool
WorkOrderTimeReportService::loading() const
{
    return m_loading;
}


QString
WorkOrderTimeReportService::errorMessage() const
{
    return m_errorMessage;
}


void
WorkOrderTimeReportService::setLoading(
    bool value
)
{
    if (m_loading == value)
        return;


    m_loading = value;

    emit loadingChanged();
}


void
WorkOrderTimeReportService::setErrorMessage(
    const QString &message
)
{
    if (m_errorMessage == message)
        return;


    m_errorMessage = message;

    emit errorMessageChanged();
}


void
WorkOrderTimeReportService::clearReports()
{
    m_reports.clear();

    emit reportsChanged();
}


void
WorkOrderTimeReportService::loadReports(
    qint64 workOrderId
)
{
    clearReports();


    if (
        m_authManager == nullptr ||
        m_authManager->accessToken().isEmpty()
    )
    {
        return;
    }


    if (workOrderId <= 0)
        return;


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
        "employee:employees(name)"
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
                    "Kunde inte hämta tidrapporter."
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


                    const QJsonObject employee =
                        object
                            .value("employee")
                            .toObject();


                    QVariantMap report;


                    report["id"] =
                        object
                            .value("id")
                            .toVariant();


                    report["employeeId"] =
                        object
                            .value("employee_id")
                            .toVariant();


                    report["employeeName"] =
                        employee
                            .value("name")
                            .toString();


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


                    const int minutes =
                        object
                            .value("worked_minutes")
                            .toInt();


                    report["workedTimeText"] =
                        workedTimeText(
                            minutes
                        );


                    report["comment"] =
                        object
                            .value("comment")
                            .toString();


                    result.append(report);
                }
            }


            m_reports =
                result;


            reply->deleteLater();

            setLoading(false);

            emit reportsChanged();
        }
    );
}