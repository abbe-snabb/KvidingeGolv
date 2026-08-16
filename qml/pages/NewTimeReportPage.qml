import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal created()

    property int employeeId: 0
    property string employeeName: ""

    property string localError: ""


    Connections {
        target: timeReportService

        function onTimeReportCreated() {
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


        RowLayout {
            Layout.fillWidth: true


            Button {
                text: "‹"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                enabled:
                    !timeReportService.saving

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                Layout.fillWidth: true

                text:
                    "Rapportera tid"

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"
            }
        }


        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true


            ColumnLayout {
                width:
                    scrollView.availableWidth

                spacing: 12


                Text {
                    text: "Arbetsorder *"

                    font.bold: true
                    color: "#26382E"
                }


                ComboBox {
                    id: workOrderCombo

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    model:
                        workOrderService.workOrders

                    textRole:
                        "projectName"

                    valueRole:
                        "id"
                }


                Text {
                    text: "Datum *"

                    font.bold: true
                    color: "#26382E"
                }


                TextField {
                    id: dateField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    text:
                        Qt.formatDate(
                            new Date(),
                            "yyyy-MM-dd"
                        )

                    placeholderText:
                        "YYYY-MM-DD"
                }


                Text {
                    text: "Starttid *"

                    font.bold: true
                    color: "#26382E"
                }


                TextField {
                    id: startField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "07:00"
                }


                Text {
                    text: "Sluttid *"

                    font.bold: true
                    color: "#26382E"
                }


                TextField {
                    id: endField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "16:00"
                }


                Text {
                    text: "Rast (minuter)"

                    font.bold: true
                    color: "#26382E"
                }


                TextField {
                    id: breakField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    text: "0"

                    placeholderText:
                        "Ex. 30"

                    inputMethodHints:
                        Qt.ImhDigitsOnly
                }


                Text {
                    text: "Kommentar"

                    font.bold: true
                    color: "#26382E"
                }


                TextArea {
                    id: commentField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 100

                    placeholderText:
                        "Kommentar om dagens arbete"

                    wrapMode:
                        TextArea.Wrap
                }


                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        timeReportService
                            .saveErrorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : timeReportService
                              .saveErrorMessage

                    color: "#B3261E"

                    wrapMode:
                        Text.WordWrap
                }


                Button {
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 10
                    Layout.bottomMargin: 30

                    enabled:
                        !timeReportService.saving &&
                        !workOrderService.loading

                    text:
                        timeReportService.saving
                        ? "Sparar..."
                        : "Spara tidrapport"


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


                        if (
                            workOrderCombo.currentIndex < 0
                        ) {
                            page.localError =
                                "Välj en arbetsorder."

                            return
                        }


                        let breakMinutes =
                            parseInt(
                                breakField.text
                            )


                        if (isNaN(breakMinutes))
                            breakMinutes = 0


                        timeReportService
                            .createTimeReport(
                                page.employeeId,
                                workOrderCombo.currentValue,
                                dateField.text,
                                startField.text,
                                endField.text,
                                breakMinutes,
                                commentField.text
                            )
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        workOrderService.loadWorkOrders()
    }
}
