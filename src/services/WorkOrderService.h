#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>
#include <QJsonValue>

class AuthManager;
class QNetworkReply;


class WorkOrderService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList workOrders
        READ workOrders
        NOTIFY workOrdersChanged
    )

    Q_PROPERTY(
        QVariantList customers
        READ customers
        NOTIFY customersChanged
    )

    Q_PROPERTY(
        QVariantList employees
        READ employees
        NOTIFY employeesChanged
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
        bool updating
        READ updating
        NOTIFY updatingChanged
    )

    Q_PROPERTY(
        QString errorMessage
        READ errorMessage
        NOTIFY errorMessageChanged
    )

    Q_PROPERTY(
        QString createErrorMessage
        READ createErrorMessage
        NOTIFY createErrorMessageChanged
    )

    Q_PROPERTY(
        QString updateErrorMessage
        READ updateErrorMessage
        NOTIFY updateErrorMessageChanged
    )

    Q_PROPERTY(
        QString selectedQuoteAmount
        READ selectedQuoteAmount
        NOTIFY selectedFinancialsChanged
    )

    Q_PROPERTY(
        QString selectedTotalCost
        READ selectedTotalCost
        NOTIFY selectedFinancialsChanged
    )

    Q_PROPERTY(
        bool financialsLoading
        READ financialsLoading
        NOTIFY financialsLoadingChanged
    )


public:
    explicit WorkOrderService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList workOrders() const;
    QVariantList customers() const;
    QVariantList employees() const;

    bool loading() const;
    bool saving() const;
    bool updating() const;

    QString errorMessage() const;
    QString createErrorMessage() const;
    QString updateErrorMessage() const;

    QString selectedQuoteAmount() const;
    QString selectedTotalCost() const;

    bool financialsLoading() const;


    Q_INVOKABLE void loadWorkOrders();

    Q_INVOKABLE void loadReferenceData();

    Q_INVOKABLE void loadEmployees();


    Q_INVOKABLE void createWorkOrder(
        qint64 customerId,
        const QString &projectName,
        const QString &address,
        const QString &description,
        const QString &startDate,
        const QString &endDate,
        const QString &status,
        qint64 responsibleEmployeeId,
        const QString &quoteAmount
    );


    Q_INVOKABLE void updateWorkOrder(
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
    );


    Q_INVOKABLE void loadWorkOrderFinancials(
        qint64 workOrderId
    );


    Q_INVOKABLE void clearWorkOrderFinancials();


signals:
    void workOrdersChanged();

    void customersChanged();

    void employeesChanged();

    void loadingChanged();

    void savingChanged();

    void updatingChanged();

    void errorMessageChanged();

    void createErrorMessageChanged();

    void updateErrorMessageChanged();

    void selectedFinancialsChanged();

    void financialsLoadingChanged();


    void workOrderCreated();

    void workOrderUpdated();


private:
    void loadCustomers();


    void setLoading(
        bool loading
    );

    void setSaving(
        bool saving
    );

    void setUpdating(
        bool updating
    );

    void setFinancialsLoading(
        bool loading
    );


    void setErrorMessage(
        const QString &message
    );

    void setCreateErrorMessage(
        const QString &message
    );

    void setUpdateErrorMessage(
        const QString &message
    );


    QNetworkReply *upsertQuoteAmount(
        qint64 workOrderId,
        const QJsonValue &quoteAmount
    );


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;


    QVariantList m_workOrders;

    QVariantList m_customers;

    QVariantList m_employees;


    bool m_loading = false;

    bool m_saving = false;

    bool m_updating = false;

    bool m_financialsLoading = false;


    QString m_errorMessage;

    QString m_createErrorMessage;

    QString m_updateErrorMessage;


    QString m_selectedQuoteAmount;

    QString m_selectedTotalCost;
};