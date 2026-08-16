import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal updated()

    property var workOrder: null
    property string localError: ""


    // -------------------------------------------------
    // FYLL I VANLIGA ARBETSORDERFÄLT
    // -------------------------------------------------

    function populateFields() {
        if (!page.workOrder)
            return

        projectNameField.text =
            page.workOrder.projectName ?? ""

        addressField.text =
            page.workOrder.address ?? ""

        descriptionField.text =
            page.workOrder.description ?? ""

        startDateField.text =
            page.workOrder.startDate ?? ""

        endDateField.text =
            page.workOrder.endDate ?? ""


        const statusIndex =
            statusCombo.find(
                page.workOrder.status ?? ""
            )

        statusCombo.currentIndex =
            statusIndex >= 0
            ? statusIndex
            : 0


        syncCustomer()

        syncResponsible()
    }


    // -------------------------------------------------
    // SÄTT RÄTT KUND I COMBOBOX
    // -------------------------------------------------

    function syncCustomer() {
        if (!page.workOrder)
            return

        customerCombo.currentValue =
            page.workOrder.customerId
    }


    // -------------------------------------------------
    // SÄTT RÄTT ANSVARIG
    // -------------------------------------------------

    function syncResponsible() {
        if (!page.workOrder)
            return


        const employeeId =
            page.workOrder
                .responsibleEmployeeId


        if (
            employeeId === null ||
            employeeId === undefined
        ) {
            responsibleCombo.currentIndex = -1
            return
        }


        responsibleCombo.currentValue =
            employeeId
    }


    // -------------------------------------------------
    // EVENTS
    // -------------------------------------------------

    Connections {
        target: workOrderService


        function onWorkOrderUpdated() {
            page.updated()
        }


        function onCustomersChanged() {
            page.syncCustomer()
        }


        function onEmployeesChanged() {
            page.syncResponsible()
        }


        // Offertbeloppet kommer separat från
        // work_order_financials.
        function onSelectedFinancialsChanged() {
            if (
                authManager.currentRole
                === "owner"
            ) {
                quoteAmountField.text =
                    workOrderService
                        .selectedQuoteAmount
            }
        }
    }


    // -------------------------------------------------
    // BAKGRUND
    // -------------------------------------------------

    Rectangle {
        anchors.fill: parent

        color: "#F6F8F5"
    }


    // -------------------------------------------------
    // PAGE
    // -------------------------------------------------

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20

        spacing: 16


        // -------------------------------------------------
        // HEADER
        // -------------------------------------------------

        RowLayout {
            Layout.fillWidth: true


            Button {
                text: "‹"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                enabled:
                    !workOrderService.updating

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                text: "Redigera arbetsorder"

                Layout.fillWidth: true

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"
            }
        }


        // -------------------------------------------------
        // FORMULÄR
        // -------------------------------------------------

        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true


            ColumnLayout {
                width:
                    scrollView.availableWidth

                spacing: 12


                // -------------------------------------------------
                // KUND
                // -------------------------------------------------

                Text {
                    text: "Kund *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                ComboBox {
                    id: customerCombo

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    model:
                        workOrderService.customers

                    textRole: "name"

                    valueRole: "id"
                }


                // -------------------------------------------------
                // PROJEKTNAMN
                // -------------------------------------------------

                Text {
                    text: "Projektnamn *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: projectNameField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Läggning parkett"
                }


                // -------------------------------------------------
                // ADRESS
                // -------------------------------------------------

                Text {
                    text: "Adress"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: addressField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Arbetsplatsens adress"
                }


                // -------------------------------------------------
                // BESKRIVNING
                // -------------------------------------------------

                Text {
                    text: "Beskrivning"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextArea {
                    id: descriptionField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 90

                    placeholderText:
                        "Beskriv arbetet"

                    wrapMode:
                        TextArea.Wrap
                }


                // -------------------------------------------------
                // STARTDATUM
                // -------------------------------------------------

                Text {
                    text: "Startdatum"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: startDateField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "YYYY-MM-DD"
                }


                // -------------------------------------------------
                // SLUTDATUM
                // -------------------------------------------------

                Text {
                    text: "Slutdatum"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: endDateField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "YYYY-MM-DD"
                }


                // -------------------------------------------------
                // STATUS
                // -------------------------------------------------

                Text {
                    text: "Status"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                ComboBox {
                    id: statusCombo

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    model: [
                        "Planerad",
                        "Pågående",
                        "Klar"
                    ]
                }


                // -------------------------------------------------
                // ANSVARIG
                // -------------------------------------------------

                Text {
                    text: "Ansvarig"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                ComboBox {
                    id: responsibleCombo

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    model:
                        workOrderService.employees

                    textRole: "name"

                    valueRole: "id"
                }


                // -------------------------------------------------
                // OFFERT
                //
                // Bara owner kan överhuvudtaget nå edit-sidan.
                // Värdet hämtas separat från financials.
                // -------------------------------------------------

                Text {
                    text: "Offertbelopp"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: quoteAmountField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        workOrderService.financialsLoading
                        ? "Hämtar..."
                        : "Ex. 25000"

                    enabled:
                        !workOrderService
                            .financialsLoading

                    inputMethodHints:
                        Qt.ImhFormattedNumbersOnly
                }


                // -------------------------------------------------
                // FEL
                // -------------------------------------------------

                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        workOrderService
                            .updateErrorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : workOrderService
                              .updateErrorMessage

                    color: "#B3261E"

                    font.pixelSize: 13

                    wrapMode:
                        Text.WordWrap
                }


                // -------------------------------------------------
                // SPARA
                // -------------------------------------------------

                Button {
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 12
                    Layout.bottomMargin: 30

                    enabled:
                        !workOrderService.updating &&
                        !workOrderService
                            .financialsLoading

                    text:
                        workOrderService.updating
                        ? "Sparar..."
                        : "Spara ändringar"


                    contentItem: Text {
                        text:
                            saveButton.text

                        color: "white"

                        font.pixelSize: 16
                        font.bold: true

                        horizontalAlignment:
                            Text.AlignHCenter

                        verticalAlignment:
                            Text.AlignVCenter
                    }


                    background: Rectangle {
                        radius: 10

                        color:
                            !saveButton.enabled
                            ? "#64736A"
                            : saveButton.down
                                ? "#1C2D22"
                                : "#174C36"
                    }


                    onClicked: {
                        page.localError = ""


                        if (!page.workOrder) {
                            page.localError =
                                "Ingen arbetsorder vald."

                            return
                        }


                        if (
                            customerCombo.currentIndex < 0 ||
                            projectNameField
                                .text
                                .trim() === ""
                        ) {
                            page.localError =
                                "Välj kund och ange projektnamn."

                            return
                        }


                        const employeeId =
                            responsibleCombo.currentIndex >= 0
                            ? responsibleCombo.currentValue
                            : 0


                        workOrderService.updateWorkOrder(
                            page.workOrder.id,
                            customerCombo.currentValue,
                            projectNameField.text,
                            addressField.text,
                            descriptionField.text,
                            startDateField.text,
                            endDateField.text,
                            statusCombo.currentText,
                            employeeId,
                            quoteAmountField.text
                        )
                    }
                }
            }
        }
    }


    // -------------------------------------------------
    // START
    // -------------------------------------------------

    Component.onCompleted: {
        page.populateFields()


        workOrderService.loadReferenceData()


        workOrderService
            .clearWorkOrderFinancials()


        if (
            page.workOrder &&
            authManager.currentRole === "owner"
        ) {
            workOrderService
                .loadWorkOrderFinancials(
                    page.workOrder.id
                )
        }
    }
}
