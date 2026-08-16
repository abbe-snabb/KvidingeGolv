import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal addRequested()
    signal editRequested(var workOrder)
    signal openRequested(var workOrder)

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
                text: "Arbetsordrar"

                Layout.fillWidth: true

                font.pixelSize: 26
                font.bold: true

                color: "#15241C"
            }

            // Bara owner får skapa arbetsorder
            Button {
                id: addButton

                visible:
                    authManager.currentRole === "owner"

                text: "+"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                onClicked: {
                    page.addRequested()
                }
            }
        }

        // -------------------------------------------------
        // LADDAR
        // -------------------------------------------------

        BusyIndicator {
            Layout.alignment: Qt.AlignHCenter

            visible:
                workOrderService.loading

            running:
                workOrderService.loading
        }

        // -------------------------------------------------
        // FEL
        // -------------------------------------------------

        Text {
            Layout.fillWidth: true

            visible:
                workOrderService.errorMessage !== ""

            text:
                workOrderService.errorMessage

            color: "#B3261E"

            font.pixelSize: 14

            wrapMode: Text.WordWrap
        }

        // -------------------------------------------------
        // TOM LISTA
        // -------------------------------------------------

        Text {
            Layout.alignment: Qt.AlignHCenter

            visible:
                !workOrderService.loading &&
                workOrderService.errorMessage === "" &&
                workOrderService.workOrders.length === 0

            text: "Inga arbetsordrar."

            color: "#68786E"

            font.pixelSize: 15
        }

        // -------------------------------------------------
        // ARBETSORDRAR
        // -------------------------------------------------

        ListView {
            id: workOrderList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model:
                workOrderService.workOrders

            delegate: Rectangle {
                required property var modelData

                width:
                    workOrderList.width

                height: 165

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"
                
                MouseArea {
                    anchors.fill: parent

                    onClicked: {
                        page.openRequested(
                            modelData
                        )
                    }
                }
                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    spacing: 12

                    // -----------------------------------------
                    // INFORMATION
                    // -----------------------------------------

                    ColumnLayout {
                        Layout.fillWidth: true
                        Layout.fillHeight: true

                        spacing: 6

                        Text {
                            text:
                                modelData.projectName

                            font.pixelSize: 18
                            font.bold: true

                            color: "#15241C"
                        }

                        Text {
                            text:
                                modelData.customerName

                            font.pixelSize: 14

                            color: "#53665A"
                        }

                        Text {
                            visible:
                                modelData.address !== ""

                            text:
                                modelData.address

                            font.pixelSize: 14

                            color: "#68786E"
                        }

                        Text {
                            visible:
                                modelData.responsibleName !== ""

                            text:
                                "Ansvarig: "
                                + modelData.responsibleName

                            font.pixelSize: 13

                            color: "#68786E"
                        }

                        Text {
                            text:
                                modelData.status

                            font.pixelSize: 13
                            font.bold: true

                            color: "#174C36"
                        }
                    }

                    // -----------------------------------------
                    // REDIGERA
                    // Bara owner ser knappen
                    // -----------------------------------------

                    Button {
                        id: editButton

                        z: 2

                        visible:
                            authManager.currentRole === "owner"

                        text: "Redigera"

                        Layout.preferredWidth: 90
                        Layout.preferredHeight: 40
                        Layout.alignment: Qt.AlignVCenter

                        contentItem: Text {
                            text:
                                editButton.text

                            color: "#174C36"

                            font.pixelSize: 13
                            font.bold: true

                            horizontalAlignment:
                                Text.AlignHCenter

                            verticalAlignment:
                                Text.AlignVCenter
                        }

                        background: Rectangle {
                            radius: 8

                            color:
                                editButton.down
                                ? "#DDE4DF"
                                : "#EEF2EF"

                            border.width: 1
                            border.color: "#CED8D1"
                        }

                        onClicked: {
                            page.editRequested(
                                modelData
                            )
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        workOrderService.loadWorkOrders()
    }
}
