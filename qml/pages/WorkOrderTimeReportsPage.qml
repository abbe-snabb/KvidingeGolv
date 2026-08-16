import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()

    property int workOrderId: 0
    property string workOrderName: ""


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

                onClicked: {
                    page.backRequested()
                }
            }


            ColumnLayout {
                Layout.fillWidth: true

                Text {
                    text: "Tidrapporter"

                    font.pixelSize: 24
                    font.bold: true

                    color: "#15241C"
                }


                Text {
                    Layout.fillWidth: true

                    text:
                        page.workOrderName

                    font.pixelSize: 12

                    color: "#68786E"

                    elide:
                        Text.ElideRight
                }
            }
        }


        Text {
            Layout.fillWidth: true

            text:
                authManager.currentRole === "owner"
                ? "Alla tidrapporter på arbetsordern"
                : "Dina tidrapporter på arbetsordern"

            font.pixelSize: 14

            color: "#68786E"
        }


        BusyIndicator {
            visible:
                workOrderTimeReportService.loading

            running:
                workOrderTimeReportService.loading

            Layout.alignment:
                Qt.AlignHCenter
        }


        Text {
            visible:
                !workOrderTimeReportService.loading &&
                workOrderTimeReportService.reports.length
                    === 0

            Layout.alignment:
                Qt.AlignHCenter

            Layout.topMargin: 30

            text:
                "Inga tidrapporter hittades."

            color: "#68786E"
        }


        ListView {
            id: reportList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model:
                workOrderTimeReportService.reports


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

                    spacing: 6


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


                        Text {
                            visible:
                                authManager.currentRole
                                === "owner"

                            text:
                                modelData.employeeName

                            font.pixelSize: 13

                            color: "#68786E"
                        }
                    }


                    Text {
                        text:
                            modelData.startTime
                            + " – "
                            + modelData.endTime

                        font.pixelSize: 15
                    }


                    Text {
                        text:
                            "Rast: "
                            + modelData.breakMinutes
                            + " min"

                        color: "#68786E"
                    }


                    Text {
                        text:
                            "Arbetad tid: "
                            + modelData.workedTimeText

                        font.bold: true
                    }


                    Text {
                        visible:
                            modelData.comment !== ""

                        Layout.fillWidth: true

                        text:
                            modelData.comment

                        wrapMode:
                            Text.WordWrap

                        color: "#53665A"
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        workOrderTimeReportService.loadReports(
            page.workOrderId
        )
    }
}
