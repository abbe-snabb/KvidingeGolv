#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QNetworkAccessManager>


class AuthManager;


class CustomerService : public QObject
{
    Q_OBJECT

    Q_PROPERTY(
        QVariantList customers
        READ customers
        NOTIFY customersChanged
    )

    Q_PROPERTY(
        QVariantList customerWorkOrders
        READ customerWorkOrders
        NOTIFY customerWorkOrdersChanged
    )

    Q_PROPERTY(
        bool loading
        READ loading
        NOTIFY loadingChanged
    )

    Q_PROPERTY(
        bool workOrdersLoading
        READ workOrdersLoading
        NOTIFY workOrdersLoadingChanged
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
    explicit CustomerService(
        AuthManager *authManager,
        QObject *parent = nullptr
    );


    QVariantList customers() const;

    QVariantList customerWorkOrders() const;


    bool loading() const;

    bool workOrdersLoading() const;

    bool saving() const;


    QString errorMessage() const;

    QString saveErrorMessage() const;


    Q_INVOKABLE void loadCustomers();


    Q_INVOKABLE void loadCustomerWorkOrders(
        qint64 customerId
    );


    Q_INVOKABLE void clearCustomerWorkOrders();


    Q_INVOKABLE void clearSaveErrorMessage();


    Q_INVOKABLE void createCustomer(
        const QString &name,
        const QString &contactPerson,
        const QString &phone,
        const QString &email,
        const QString &address
    );


    Q_INVOKABLE void updateCustomer(
        qint64 customerId,
        const QString &name,
        const QString &contactPerson,
        const QString &phone,
        const QString &email,
        const QString &address
    );


signals:
    void customersChanged();

    void customerWorkOrdersChanged();

    void loadingChanged();

    void workOrdersLoadingChanged();

    void savingChanged();

    void errorMessageChanged();

    void saveErrorMessageChanged();


    void customerCreated();

    void customerUpdated();


private:
    void setLoading(
        bool loading
    );

    void setWorkOrdersLoading(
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


    AuthManager *m_authManager = nullptr;

    QNetworkAccessManager m_networkManager;


    QVariantList m_customers;

    QVariantList m_customerWorkOrders;


    bool m_loading = false;

    bool m_workOrdersLoading = false;

    bool m_saving = false;


    QString m_errorMessage;

    QString m_saveErrorMessage;
};