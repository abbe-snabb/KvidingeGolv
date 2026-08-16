import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal addRequested()
    signal editRequested(var report)

    property int employeeId: 0
    property string employeeName: ""

    property bool isOwnReports:
        employeeId ===
        authManager.currentEmployeeId


    Rectangle {
        anchors.fill: parent

        color: "#F6F8F5"
    }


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

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                Layout.fillWidth: true

                text:
                    page.isOwnReports
                    ? "Mina tidrapporter"
                    : page.employeeName

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"

                elide: Text.ElideRight
            }


            Button {
                visible:
                    page.isOwnReports

                text: "+"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                onClicked: {
                    page.addRequested()
                }
            }
        }


        Text {
            visible:
                !page.isOwnReports

            text:
                "Tidrapporter för "
                + page.employeeName

            font.pixelSize: 14

            color: "#68786E"
        }


        BusyIndicator {
            visible:
                timeReportService.loading

            running:
                timeReportService.loading

            Layout.alignment:
                Qt.AlignHCenter
        }


        Text {
            Layout.fillWidth: true

            visible:
                timeReportService.errorMessage !== ""

            text:
                timeReportService.errorMessage

            color: "#B3261E"

            wrapMode:
                Text.WordWrap
        }


        Text {
            visible:
                !timeReportService.loading &&
                timeReportService
                    .timeReports.length === 0

            Layout.alignment:
                Qt.AlignHCenter

            Layout.topMargin: 30

            text:
                page.isOwnReports
                ? "Du har inga tidrapporter ännu."
                : "Inga tidrapporter hittades."

            color: "#68786E"
        }


        ListView {
            id: reportList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model:
                timeReportService.timeReports


            delegate: Rectangle {
                required property var modelData

                width:
                    reportList.width

                height:
                    reportColumn.implicitHeight
                    + 32

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"


                ColumnLayout {
                    id: reportColumn

                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top

                    anchors.margins: 16

                    spacing: 7


                    RowLayout {
                        Layout.fillWidth: true


                        Text {
                            Layout.fillWidth: true

                            text:
                                modelData.date

                            font.pixelSize: 17
                            font.bold: true

                            color: "#15241C"
                        }


                        Button {
                            visible:
                                page.isOwnReports

                            text:
                                "Redigera"

                            onClicked: {
                                page.editRequested(
                                    modelData
                                )
                            }
                        }
                    }


                    Text {
                        text:
                            modelData.projectName

                        font.pixelSize: 16
                        font.bold: true

                        color: "#174C36"
                    }


                    Text {
                        visible:
                            modelData.address !== ""

                        text:
                            modelData.address

                        font.pixelSize: 13

                        color: "#68786E"
                    }


                    Text {
                        text:
                            modelData.startTime
                            + " – "
                            + modelData.endTime

                        font.pixelSize: 15

                        color: "#26382E"
                    }


                    Text {
                        text:
                            "Rast: "
                            + modelData.breakMinutes
                            + " min"

                        font.pixelSize: 13

                        color: "#68786E"
                    }


                    Text {
                        text:
                            "Arbetad tid: "
                            + modelData.workedTimeText

                        font.pixelSize: 15
                        font.bold: true

                        color: "#15241C"
                    }


                    Text {
                        visible:
                            modelData.comment !== ""

                        Layout.fillWidth: true

                        text:
                            modelData.comment

                        font.pixelSize: 14

                        color: "#53665A"

                        wrapMode:
                            Text.WordWrap
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        timeReportService.loadTimeReports(
            page.employeeId
        )
    }
}
