import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal employeeRequested(
        int employeeId,
        string employeeName
    )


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
                text: "Tidrapportering"

                Layout.fillWidth: true

                font.pixelSize: 26
                font.bold: true

                color: "#15241C"
            }
        }


        Text {
            Layout.fillWidth: true

            text:
                "Välj personal för att se tidrapporter"

            font.pixelSize: 14

            color: "#68786E"
        }


        Text {
            visible:
                workOrderService.employees.length === 0

            Layout.alignment:
                Qt.AlignHCenter

            Layout.topMargin: 30

            text:
                "Ingen personal hittades."

            color: "#68786E"
        }


        ListView {
            id: employeeList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model:
                workOrderService.employees


            delegate: Rectangle {
                required property var modelData

                width:
                    employeeList.width

                height: 90

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"


                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    spacing: 12


                    ColumnLayout {
                        Layout.fillWidth: true

                        spacing: 5


                        Text {
                            text:
                                modelData.name

                            font.pixelSize: 18
                            font.bold: true

                            color: "#15241C"
                        }


                        Text {
                            visible:
                                modelData.jobTitle !== ""

                            text:
                                modelData.jobTitle

                            font.pixelSize: 13

                            color: "#68786E"
                        }
                    }


                    Text {
                        text: "›"

                        font.pixelSize: 26

                        color: "#68786E"
                    }
                }


                MouseArea {
                    anchors.fill: parent

                    onClicked: {
                        page.employeeRequested(
                            modelData.id,
                            modelData.name
                        )
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        workOrderService.loadEmployees()
    }
}
