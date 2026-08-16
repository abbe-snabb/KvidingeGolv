#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "src/auth/AuthManager.h"

#include "src/services/WorkOrderService.h"
#include "src/services/UserService.h"
#include "src/services/TimeReportService.h"
#include "src/services/CustomerService.h"

#include "src/services/MaterialService.h"
#include "src/services/PhotoService.h"
#include "src/services/SignatureService.h"
#include "src/services/WorkOrderTimeReportService.h"


int main(
    int argc,
    char *argv[]
)
{
    QGuiApplication app(
        argc,
        argv
    );


    QQmlApplicationEngine engine;


    // =====================================================
    // SERVICES
    // =====================================================

    AuthManager authManager;


    WorkOrderService workOrderService(
        &authManager
    );


    UserService userService(
        &authManager
    );


    TimeReportService timeReportService(
        &authManager
    );


    CustomerService customerService(
        &authManager
    );


    MaterialService materialService(
        &authManager
    );


    PhotoService photoService(
        &authManager
    );


    SignatureService signatureService(
        &authManager
    );


    WorkOrderTimeReportService
        workOrderTimeReportService(
            &authManager
        );


    // =====================================================
    // QML CONTEXT
    // =====================================================

    engine
        .rootContext()
        ->setContextProperty(
            "authManager",
            &authManager
        );


    engine
        .rootContext()
        ->setContextProperty(
            "workOrderService",
            &workOrderService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "userService",
            &userService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "timeReportService",
            &timeReportService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "customerService",
            &customerService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "materialService",
            &materialService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "photoService",
            &photoService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "signatureService",
            &signatureService
        );


    engine
        .rootContext()
        ->setContextProperty(
            "workOrderTimeReportService",
            &workOrderTimeReportService
        );


    // =====================================================
    // LOAD QML
    // =====================================================

    engine.loadFromModule(
        "KvidingeGolv",
        "Main"
    );


    if (
        engine.rootObjects().isEmpty()
    )
    {
        return -1;
    }


    return app.exec();
}