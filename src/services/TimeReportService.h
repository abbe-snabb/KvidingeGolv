#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>


class AuthManager;


class TimeReportService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList timeReports
        READ timeReports
        NOTIFY timeReportsChanged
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
    explicit TimeReportService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList timeReports() const;

    bool loading() const;

    bool saving() const;

    QString errorMessage() const;

    QString saveErrorMessage() const;


    Q_INVOKABLE void loadTimeReports(
        qint64 employeeId
    );


    Q_INVOKABLE void createTimeReport(
        qint64 employeeId,
        qint64 workOrderId,
        const QString &date,
        const QString &startTime,
        const QString &endTime,
        int breakMinutes,
        const QString &comment
    );


    Q_INVOKABLE void updateTimeReport(
        qint64 reportId,
        qint64 employeeId,
        qint64 workOrderId,
        const QString &date,
        const QString &startTime,
        const QString &endTime,
        int breakMinutes,
        const QString &comment
    );


signals:
    void timeReportsChanged();

    void loadingChanged();

    void savingChanged();

    void errorMessageChanged();

    void saveErrorMessageChanged();

    void timeReportCreated();

    void timeReportUpdated();


private:
    void setLoading(
        bool loading
    );

    void setSaving(
        bool saving
    );

    void setErrorMessage(
        const QString &message
    );

    void setSaveErrorMessage(
        const QString &message
    );


    bool validateInput(
        qint64 employeeId,
        qint64 workOrderId,
        const QString &date,
        const QString &startTime,
        const QString &endTime,
        int breakMinutes
    );


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;


    QVariantList m_timeReports;


    bool m_loading = false;

    bool m_saving = false;


    QString m_errorMessage;

    QString m_saveErrorMessage;
};