import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal created()

    property string localError: ""

    Connections {
        target: workOrderService

        function onWorkOrderCreated() {
            page.created()
        }
    }


    Rectangle {
        anchors.fill: parent
        color: "#F6F8F5"
    }


    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20

        spacing: 16


        // HEADER
        RowLayout {
            Layout.fillWidth: true

            Button {
                text: "‹"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                onClicked: {
                    page.backRequested()
                }
            }

            Text {
                text: "Ny arbetsorder"

                font.pixelSize: 26
                font.bold: true

                color: "#15241C"

                Layout.fillWidth: true
            }
        }


        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true


            ColumnLayout {
                width: scrollView.availableWidth

                spacing: 12


                // ---------------------
                // KUND
                // ---------------------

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


                // ---------------------
                // PROJEKTNAMN
                // ---------------------

                Text {
                    text: "Projektnamn *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"

                    Layout.topMargin: 6
                }


                TextField {
                    id: projectNameField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Läggning parkett"
                }


                // ---------------------
                // ADRESS
                // ---------------------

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


                // ---------------------
                // BESKRIVNING
                // ---------------------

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


                // ---------------------
                // DATUM
                // ---------------------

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


                // ---------------------
                // STATUS
                // ---------------------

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


                // ---------------------
                // ANSVARIG
                // ---------------------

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


                // ---------------------
                // OFFERT
                // ---------------------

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
                        "Ex. 25000"

                    inputMethodHints:
                        Qt.ImhFormattedNumbersOnly
                }


                // ---------------------
                // FEL
                // ---------------------

                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        workOrderService
                            .createErrorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : workOrderService
                              .createErrorMessage

                    color: "#B3261E"

                    font.pixelSize: 13

                    wrapMode:
                        Text.WordWrap
                }


                // ---------------------
                // SPARA
                // ---------------------

                Button {
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 12
                    Layout.bottomMargin: 30

                    enabled:
                        !workOrderService.saving

                    text:
                        workOrderService.saving
                        ? "Sparar..."
                        : "Skapa arbetsorder"


                    contentItem: Text {
                        text: saveButton.text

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


                        workOrderService.createWorkOrder(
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


    Component.onCompleted: {
        workOrderService.loadReferenceData()
    }
}
