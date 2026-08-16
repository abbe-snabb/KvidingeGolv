import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal addRequested()
    signal openRequested(var customer)


    Rectangle {
        anchors.fill: parent

        color: "#F6F8F5"
    }


    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20

        spacing: 16


        // =================================================
        // HEADER
        // =================================================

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
                text: "Kunder"

                Layout.fillWidth: true

                font.pixelSize: 26
                font.bold: true

                color: "#15241C"
            }


            // Bara owner får skapa kunder
            Button {
                visible:
                    authManager.currentRole
                    === "owner"

                text: "+"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                onClicked: {
                    page.addRequested()
                }
            }
        }


        // =================================================
        // SUBTITLE
        // =================================================

        Text {
            Layout.fillWidth: true

            text:
                authManager.currentRole === "owner"
                ? "Hantera företagets kunder"
                : "Företagets kunder"

            font.pixelSize: 14

            color: "#68786E"
        }


        // =================================================
        // LOADING
        // =================================================

        BusyIndicator {
            visible:
                customerService.loading

            running:
                customerService.loading

            Layout.alignment:
                Qt.AlignHCenter
        }


        // =================================================
        // ERROR
        // =================================================

        Text {
            Layout.fillWidth: true

            visible:
                customerService.errorMessage
                !== ""

            text:
                customerService.errorMessage

            color: "#B3261E"

            font.pixelSize: 14

            wrapMode:
                Text.WordWrap
        }


        // =================================================
        // EMPTY
        // =================================================

        Text {
            visible:
                !customerService.loading &&
                customerService.errorMessage === "" &&
                customerService.customers.length === 0

            Layout.alignment:
                Qt.AlignHCenter

            Layout.topMargin: 30

            text:
                "Inga kunder hittades."

            font.pixelSize: 15

            color: "#68786E"
        }


        // =================================================
        // CUSTOMER LIST
        // =================================================

        ListView {
            id: customerList

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true

            spacing: 12

            model:
                customerService.customers


            delegate: Rectangle {
                required property var modelData

                width:
                    customerList.width

                height:
                    customerColumn.implicitHeight
                    + 32

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"


                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    spacing: 12


                    ColumnLayout {
                        id: customerColumn

                        Layout.fillWidth: true

                        spacing: 5


                        Text {
                            Layout.fillWidth: true

                            text:
                                modelData.name

                            font.pixelSize: 18
                            font.bold: true

                            color: "#15241C"

                            elide:
                                Text.ElideRight
                        }


                        Text {
                            Layout.fillWidth: true

                            visible:
                                modelData.contactPerson
                                !== ""

                            text:
                                modelData.contactPerson

                            font.pixelSize: 14

                            color: "#53665A"

                            elide:
                                Text.ElideRight
                        }


                        Text {
                            Layout.fillWidth: true

                            visible:
                                modelData.phone
                                !== ""

                            text:
                                modelData.phone

                            font.pixelSize: 13

                            color: "#68786E"
                        }


                        Text {
                            Layout.fillWidth: true

                            visible:
                                modelData.address
                                !== ""

                            text:
                                modelData.address

                            font.pixelSize: 13

                            color: "#68786E"

                            elide:
                                Text.ElideRight
                        }
                    }


                    Text {
                        text: "›"

                        font.pixelSize: 28

                        color: "#68786E"
                    }
                }


                MouseArea {
                    anchors.fill: parent

                    onClicked: {
                        page.openRequested(
                            modelData
                        )
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        customerService.loadCustomers()
    }
}
