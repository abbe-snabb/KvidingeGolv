import QtQuick
import QtQuick.Controls.Basic
import "qml/Theme.js" as Theme
import "qml/pages"


ApplicationWindow {
    id: root

    // -----------------------------------------------------
    // Desktop preview size.
    //
    // På iPhone bestämmer iOS själv den verkliga
    // fönsterstorleken.
    // -----------------------------------------------------

    width:
        Qt.platform.os === "ios"
        ? 390
        : 390

    height:
        Qt.platform.os === "ios"
        ? 844
        : 844


    // Viktigt:
    // tvinga INTE en minimumstorlek på iPhone.
    minimumWidth:
        Qt.platform.os === "ios"
        ? 0
        : 350

    minimumHeight:
        Qt.platform.os === "ios"
        ? 0
        : 650


    visible: true

    title: "Kvidinge Golv"

    color: Theme.background
    palette.window:
    Theme.background

    palette.windowText:
        Theme.text

    palette.base:
        Theme.surface

    palette.alternateBase:
        Theme.surfaceSoft

    palette.text:
        Theme.text

    palette.button:
        Theme.primary

    palette.buttonText:
        Theme.textOnGreen

    palette.highlight:
        Theme.accent

    palette.highlightedText:
        Theme.textOnGreen

    palette.placeholderText:
        Theme.textMuted

    palette.mid:
        Theme.border

    // =====================================================
    // WORK ORDER STATE
    // =====================================================

    property var selectedWorkOrder: null

    property var selectedMaterial: null


    // =====================================================
    // CUSTOMER STATE
    // =====================================================

    property var selectedCustomer: null


    // =====================================================
    // TIME REPORT STATE
    // =====================================================

    property int selectedTimeReportEmployeeId: 0

    property string selectedTimeReportEmployeeName: ""

    property var selectedTimeReport: null


    // =====================================================
    // REFRESH SELECTED WORK ORDER
    // =====================================================

    function refreshSelectedWorkOrder() {

        if (!root.selectedWorkOrder)
            return


        const selectedId =
            Number(
                root.selectedWorkOrder.id
            )


        const orders =
            workOrderService.workOrders


        for (
            let i = 0;
            i < orders.length;
            ++i
        ) {
            if (
                Number(orders[i].id)
                === selectedId
            ) {
                root.selectedWorkOrder =
                    orders[i]

                return
            }
        }
    }


    // =====================================================
    // REFRESH SELECTED CUSTOMER
    // =====================================================

    function refreshSelectedCustomer() {

        if (!root.selectedCustomer)
            return


        const selectedId =
            Number(
                root.selectedCustomer.id
            )


        const customers =
            customerService.customers


        for (
            let i = 0;
            i < customers.length;
            ++i
        ) {
            if (
                Number(customers[i].id)
                === selectedId
            ) {
                root.selectedCustomer =
                    customers[i]

                return
            }
        }
    }


    // =====================================================
    // AUTH
    // =====================================================

    Connections {
        target: authManager


        function onLoggedOut() {

            root.selectedWorkOrder = null

            root.selectedMaterial = null

            root.selectedCustomer = null

            root.selectedTimeReport = null

            root.selectedTimeReportEmployeeId = 0

            root.selectedTimeReportEmployeeName = ""


            stackView.clear()


            stackView.push(
                loginPageComponent
            )
        }
    }


    // =====================================================
    // WORK ORDER EVENTS
    // =====================================================

    Connections {
        target: workOrderService


        function onWorkOrdersChanged() {

            root.refreshSelectedWorkOrder()


            if (root.selectedCustomer) {

                customerService
                    .loadCustomerWorkOrders(
                        root.selectedCustomer.id
                    )
            }
        }
    }


    // =====================================================
    // CUSTOMER EVENTS
    // =====================================================

    Connections {
        target: customerService


        function onCustomersChanged() {
            root.refreshSelectedCustomer()
        }
    }


    // =====================================================
    // STACK
    // =====================================================

    StackView {
        id: stackView

        anchors.fill: parent

        initialItem:
            loginPageComponent
    }


    // =====================================================
    // LOGIN
    // =====================================================

    Component {
        id: loginPageComponent


        LoginPage {

            onLoginSucceeded: {
                stackView.replace(
                    homePageComponent
                )
            }
        }
    }


    // =====================================================
    // HOME
    // =====================================================

    Component {
        id: homePageComponent


        HomePage {

            onWorkOrdersRequested: {

                stackView.push(
                    workOrdersPageComponent
                )
            }


            onTimeReportingRequested: {

                if (
                    authManager.currentRole
                    === "owner"
                ) {
                    stackView.push(
                        timeReportEmployeesPageComponent
                    )

                    return
                }


                root.selectedTimeReportEmployeeId =
                    authManager.currentEmployeeId


                root.selectedTimeReportEmployeeName =
                    authManager.currentName


                stackView.push(
                    timeReportsPageComponent
                )
            }


            onCustomersRequested: {

                stackView.push(
                    customersPageComponent
                )
            }


            onPersonnelRequested: {

                stackView.push(
                    personnelPageComponent
                )
            }
        }
    }


    // =====================================================
    // WORK ORDERS
    // =====================================================

    Component {
        id: workOrdersPageComponent


        WorkOrdersPage {

            onBackRequested: {

                root.selectedWorkOrder =
                    null


                stackView.pop()
            }


            onAddRequested: {

                stackView.push(
                    newWorkOrderPageComponent
                )
            }


            onEditRequested:
                function(workOrder) {

                    root.selectedWorkOrder =
                        workOrder


                    stackView.push(
                        editWorkOrderPageComponent
                    )
                }


            onOpenRequested:
                function(workOrder) {

                    root.selectedWorkOrder =
                        workOrder


                    stackView.push(
                        workOrderDetailsPageComponent
                    )
                }
        }
    }


    // =====================================================
    // NEW WORK ORDER
    // =====================================================

    Component {
        id: newWorkOrderPageComponent


        NewWorkOrderPage {

            onBackRequested: {
                stackView.pop()
            }


            onCreated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // EDIT WORK ORDER
    // =====================================================

    Component {
        id: editWorkOrderPageComponent


        EditWorkOrderPage {

            workOrder:
                root.selectedWorkOrder


            onBackRequested: {
                stackView.pop()
            }


            onUpdated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // WORK ORDER DETAILS
    // =====================================================

    Component {
        id: workOrderDetailsPageComponent


        WorkOrderDetailsPage {

            workOrder:
                root.selectedWorkOrder


            onBackRequested: {

                workOrderService
                    .clearWorkOrderFinancials()


                root.selectedWorkOrder =
                    null


                stackView.pop()
            }


            onEditRequested:
                function(workOrder) {

                    root.selectedWorkOrder =
                        workOrder


                    stackView.push(
                        editWorkOrderPageComponent
                    )
                }


            onTimeReportsRequested: {

                stackView.push(
                    workOrderTimeReportsPageComponent
                )
            }


            onMaterialsRequested: {

                stackView.push(
                    materialsPageComponent
                )
            }


            onPhotosRequested: {

                stackView.push(
                    photosPageComponent
                )
            }


            onSignaturesRequested: {

                stackView.push(
                    signaturesPageComponent
                )
            }
        }
    }


    // =====================================================
    // WORK ORDER TIME REPORTS
    // =====================================================

    Component {
        id: workOrderTimeReportsPageComponent


        WorkOrderTimeReportsPage {

            workOrderId:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.id
                : 0


            workOrderName:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.projectName
                : ""


            onBackRequested: {

                workOrderTimeReportService
                    .clearReports()


                stackView.pop()
            }
        }
    }


    // =====================================================
    // MATERIALS
    // =====================================================

    Component {
        id: materialsPageComponent


        MaterialsPage {

            workOrderId:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.id
                : 0


            workOrderName:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.projectName
                : ""


            onBackRequested: {

                root.selectedMaterial =
                    null


                stackView.pop()
            }


            onAddRequested: {

                stackView.push(
                    newMaterialPageComponent
                )
            }


            onEditRequested:
                function(material) {

                    root.selectedMaterial =
                        material


                    stackView.push(
                        editMaterialPageComponent
                    )
                }
        }
    }


    // =====================================================
    // NEW MATERIAL
    // =====================================================

    Component {
        id: newMaterialPageComponent


        NewMaterialPage {

            workOrderId:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.id
                : 0


            onBackRequested: {
                stackView.pop()
            }


            onCreated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // EDIT MATERIAL
    // =====================================================

    Component {
        id: editMaterialPageComponent


        EditMaterialPage {

            material:
                root.selectedMaterial


            onBackRequested: {

                root.selectedMaterial =
                    null


                stackView.pop()
            }


            onUpdated: {

                root.selectedMaterial =
                    null


                stackView.pop()
            }
        }
    }


    // =====================================================
    // PHOTOS
    // =====================================================

    Component {
        id: photosPageComponent


        PhotosPage {

            workOrderId:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.id
                : 0


            workOrderName:
                root.selectedWorkOrder
                ? root.selectedWorkOrder.projectName
                : ""


            onBackRequested: {

                photoService.clearPhotos()

                stackView.pop()
            }
        }
    }


    // =====================================================
    // SIGNATURES
    // =====================================================

    Component {
        id: signaturesPageComponent


        SignaturesPage {

            workOrder:
                root.selectedWorkOrder


            onBackRequested: {

                signatureService
                    .clearSignatures()


                stackView.pop()
            }
        }
    }


    // =====================================================
    // CUSTOMERS
    // =====================================================

    Component {
        id: customersPageComponent


        CustomersPage {

            onBackRequested: {

                root.selectedCustomer =
                    null


                stackView.pop()
            }


            onAddRequested: {

                stackView.push(
                    newCustomerPageComponent
                )
            }


            onOpenRequested:
                function(customer) {

                    root.selectedCustomer =
                        customer


                    stackView.push(
                        customerDetailsPageComponent
                    )
                }
        }
    }


    // =====================================================
    // CUSTOMER DETAILS
    // =====================================================

    Component {
        id: customerDetailsPageComponent


        CustomerDetailsPage {

            customer:
                root.selectedCustomer


            onBackRequested: {

                customerService
                    .clearCustomerWorkOrders()


                root.selectedCustomer =
                    null


                stackView.pop()
            }


            onEditRequested:
                function(customer) {

                    root.selectedCustomer =
                        customer


                    stackView.push(
                        editCustomerPageComponent
                    )
                }


            onWorkOrderRequested:
                function(workOrder) {

                    root.selectedWorkOrder =
                        workOrder


                    stackView.push(
                        workOrderDetailsPageComponent
                    )
                }
        }
    }


    // =====================================================
    // NEW CUSTOMER
    // =====================================================

    Component {
        id: newCustomerPageComponent


        NewCustomerPage {

            onBackRequested: {
                stackView.pop()
            }


            onCreated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // EDIT CUSTOMER
    // =====================================================

    Component {
        id: editCustomerPageComponent


        EditCustomerPage {

            customer:
                root.selectedCustomer


            onBackRequested: {
                stackView.pop()
            }


            onUpdated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // TIME REPORT EMPLOYEE SELECT
    // =====================================================

    Component {
        id: timeReportEmployeesPageComponent


        TimeReportEmployeesPage {

            onBackRequested: {
                stackView.pop()
            }


            onEmployeeRequested:
                function(
                    employeeId,
                    employeeName
                ) {

                    root.selectedTimeReportEmployeeId =
                        employeeId


                    root.selectedTimeReportEmployeeName =
                        employeeName


                    root.selectedTimeReport =
                        null


                    stackView.push(
                        timeReportsPageComponent
                    )
                }
        }
    }


    // =====================================================
    // TIME REPORTS
    // =====================================================

    Component {
        id: timeReportsPageComponent


        TimeReportsPage {

            employeeId:
                root.selectedTimeReportEmployeeId


            employeeName:
                root.selectedTimeReportEmployeeName


            onBackRequested: {

                root.selectedTimeReport =
                    null


                stackView.pop()
            }


            onAddRequested: {

                stackView.push(
                    newTimeReportPageComponent
                )
            }


            onEditRequested:
                function(report) {

                    root.selectedTimeReport =
                        report


                    stackView.push(
                        editTimeReportPageComponent
                    )
                }
        }
    }


    // =====================================================
    // NEW TIME REPORT
    // =====================================================

    Component {
        id: newTimeReportPageComponent


        NewTimeReportPage {

            employeeId:
                root.selectedTimeReportEmployeeId


            employeeName:
                root.selectedTimeReportEmployeeName


            onBackRequested: {
                stackView.pop()
            }


            onCreated: {
                stackView.pop()
            }
        }
    }


    // =====================================================
    // EDIT TIME REPORT
    // =====================================================

    Component {
        id: editTimeReportPageComponent


        EditTimeReportPage {

            report:
                root.selectedTimeReport


            onBackRequested: {

                root.selectedTimeReport =
                    null


                stackView.pop()
            }


            onUpdated: {

                root.selectedTimeReport =
                    null


                stackView.pop()
            }
        }
    }


    // =====================================================
    // PERSONNEL
    // =====================================================

    Component {
        id: personnelPageComponent


        PersonnelPage {

            onBackRequested: {
                stackView.pop()
            }


            onCreateProfileRequested: {

                stackView.push(
                    newProfilePageComponent
                )
            }
        }
    }


    // =====================================================
    // NEW PROFILE
    // =====================================================

    Component {
        id: newProfilePageComponent


        NewProfilePage {

            onBackRequested: {
                stackView.pop()
            }


            onCreated: {

                workOrderService
                    .loadEmployees()


                stackView.pop()
            }
        }
    }
}