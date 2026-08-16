#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>


class AuthManager;


class WorkOrderTimeReportService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList reports
        READ reports
        NOTIFY reportsChanged
    )

    Q_PROPERTY(
        bool loading
        READ loading
        NOTIFY loadingChanged
    )

    Q_PROPERTY(
        QString errorMessage
        READ errorMessage
        NOTIFY errorMessageChanged
    )


public:
    explicit WorkOrderTimeReportService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList reports() const;

    bool loading() const;

    QString errorMessage() const;


    Q_INVOKABLE void loadReports(
        qint64 workOrderId
    );


    Q_INVOKABLE void clearReports();


signals:
    void reportsChanged();

    void loadingChanged();

    void errorMessageChanged();


private:
    void setLoading(
        bool value
    );

    void setErrorMessage(
        const QString &message
    );


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;

    QVariantList m_reports;

    bool m_loading = false;

    QString m_errorMessage;
};