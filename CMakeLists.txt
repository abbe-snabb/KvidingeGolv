cmake_minimum_required(VERSION 3.16)


project(
    KvidingeGolv
    VERSION 0.1
    LANGUAGES CXX
)


set(
    CMAKE_CXX_STANDARD
    20
)

set(
    CMAKE_CXX_STANDARD_REQUIRED
    ON
)


find_package(
    Qt6
    REQUIRED COMPONENTS
        Quick
        Network
)


qt_standard_project_setup(
    REQUIRES 6.5
)


# =========================================================
# EXECUTABLE
# =========================================================

qt_add_executable(
    appKvidingeGolv

    main.cpp

    src/auth/AuthManager.h
    src/auth/AuthManager.cpp

    src/config/SupabaseConfig.h

    src/services/WorkOrderService.h
    src/services/WorkOrderService.cpp

    src/services/UserService.h
    src/services/UserService.cpp

    src/services/TimeReportService.h
    src/services/TimeReportService.cpp

    src/services/CustomerService.h
    src/services/CustomerService.cpp

    src/services/MaterialService.h
    src/services/MaterialService.cpp

    src/services/PhotoService.h
    src/services/PhotoService.cpp

    src/services/SignatureService.h
    src/services/SignatureService.cpp

    src/services/WorkOrderTimeReportService.h
    src/services/WorkOrderTimeReportService.cpp
)


# =========================================================
# QML
# =========================================================

qt_add_qml_module(
    appKvidingeGolv

    URI KvidingeGolv

    VERSION 1.0

    QML_FILES

        Main.qml

        qml/Theme.js

        qml/pages/LoginPage.qml
        qml/pages/HomePage.qml

        qml/pages/WorkOrdersPage.qml
        qml/pages/NewWorkOrderPage.qml
        qml/pages/EditWorkOrderPage.qml
        qml/pages/WorkOrderDetailsPage.qml

        qml/pages/PersonnelPage.qml
        qml/pages/NewProfilePage.qml

        qml/pages/TimeReportEmployeesPage.qml
        qml/pages/TimeReportsPage.qml
        qml/pages/NewTimeReportPage.qml
        qml/pages/EditTimeReportPage.qml

        qml/pages/CustomersPage.qml
        qml/pages/CustomerDetailsPage.qml
        qml/pages/NewCustomerPage.qml
        qml/pages/EditCustomerPage.qml

        qml/pages/MaterialsPage.qml
        qml/pages/NewMaterialPage.qml
        qml/pages/EditMaterialPage.qml

        qml/pages/WorkOrderTimeReportsPage.qml
        qml/pages/PhotosPage.qml
        qml/pages/SignaturesPage.qml

    RESOURCES

        assets/kvidingegolv_logo.png
)

# =========================================================
# IOS
# =========================================================

if(IOS)

    set(
        CMAKE_OSX_DEPLOYMENT_TARGET
        "17.0"
    )


    set_target_properties(
        appKvidingeGolv

        PROPERTIES

            MACOSX_BUNDLE TRUE

            MACOSX_BUNDLE_BUNDLE_NAME
                "Kvidinge Golv"

            MACOSX_BUNDLE_GUI_IDENTIFIER
                "se.kvidingegolv.prototype"

            MACOSX_BUNDLE_SHORT_VERSION_STRING
                "0.1.0"

            MACOSX_BUNDLE_BUNDLE_VERSION
                "1"

            XCODE_ATTRIBUTE_PRODUCT_BUNDLE_IDENTIFIER
                "se.kvidingegolv.prototype"

            XCODE_ATTRIBUTE_TARGETED_DEVICE_FAMILY
                "1"

            XCODE_ATTRIBUTE_MARKETING_VERSION
                "0.1.0"

            XCODE_ATTRIBUTE_CURRENT_PROJECT_VERSION
                "1"
    )

endif()


# =========================================================
# LIBRARIES
# =========================================================

target_link_libraries(
    appKvidingeGolv

    PRIVATE

        Qt6::Quick
        Qt6::Network
)


# =========================================================
# WINDOWS
# =========================================================

set_target_properties(
    appKvidingeGolv

    PROPERTIES

        WIN32_EXECUTABLE TRUE
)