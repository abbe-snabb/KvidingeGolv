import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()

    signal editRequested(
        var customer
    )

    signal workOrderRequested(
        var workOrder
    )


    property var customer: null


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
                Layout.fillWidth: true

                text:
                    page.customer
                    ? page.customer.name
                    : "Kund"

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"

                elide:
                    Text.ElideRight
            }


            // Bara owner får redigera
            Button {
                id: editButton

                visible:
                    authManager.currentRole
                    === "owner"

                text: "Redigera"

                Layout.preferredHeight: 42


                onClicked: {
                    if (!page.customer)
                        return

                    page.editRequested(
                        page.customer
                    )
                }
            }
        }


        // =================================================
        // CONTENT
        // =================================================

        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true


            ColumnLayout {
                width:
                    scrollView.availableWidth

                spacing: 14


                // =========================================
                // CUSTOMER INFORMATION
                // =========================================

                Rectangle {
                    Layout.fillWidth: true

                    implicitHeight:
                        infoColumn.implicitHeight
                        + 32

                    radius: 12

                    color: "#FFFFFF"

                    border.width: 1
                    border.color: "#DCE7DF"


                    ColumnLayout {
                        id: infoColumn

                        anchors.left:
                            parent.left

                        anchors.right:
                            parent.right

                        anchors.top:
                            parent.top

                        anchors.margins: 16

                        spacing: 12


                        Text {
                            text:
                                "Kontaktuppgifter"

                            font.pixelSize: 17
                            font.bold: true

                            color: "#174C36"
                        }


                        // ---------------------------------
                        // CONTACT PERSON
                        // ---------------------------------

                        ColumnLayout {
                            Layout.fillWidth: true

                            spacing: 3


                            Text {
                                text:
                                    "Kontaktperson"

                                font.pixelSize: 12
                                font.bold: true

                                color: "#68786E"
                            }


                            Text {
                                Layout.fillWidth: true

                                text:
                                    page.customer &&
                                    page.customer.contactPerson !== ""
                                    ? page.customer.contactPerson
                                    : "–"

                                font.pixelSize: 16

                                color: "#15241C"

                                wrapMode:
                                    Text.WordWrap
                            }
                        }


                        // ---------------------------------
                        // PHONE
                        // ---------------------------------

                        ColumnLayout {
                            Layout.fillWidth: true

                            spacing: 3


                            Text {
                                text: "Telefon"

                                font.pixelSize: 12
                                font.bold: true

                                color: "#68786E"
                            }


                            Text {
                                Layout.fillWidth: true

                                text:
                                    page.customer &&
                                    page.customer.phone !== ""
                                    ? page.customer.phone
                                    : "–"

                                font.pixelSize: 16

                                color: "#15241C"
                            }
                        }


                        // ---------------------------------
                        // EMAIL
                        // ---------------------------------

                        ColumnLayout {
                            Layout.fillWidth: true

                            spacing: 3


                            Text {
                                text: "E-post"

                                font.pixelSize: 12
                                font.bold: true

                                color: "#68786E"
                            }


                            Text {
                                Layout.fillWidth: true

                                text:
                                    page.customer &&
                                    page.customer.email !== ""
                                    ? page.customer.email
                                    : "–"

                                font.pixelSize: 16

                                color: "#15241C"

                                wrapMode:
                                    Text.WrapAnywhere
                            }
                        }


                        // ---------------------------------
                        // ADDRESS
                        // ---------------------------------

                        ColumnLayout {
                            Layout.fillWidth: true

                            spacing: 3


                            Text {
                                text: "Adress"

                                font.pixelSize: 12
                                font.bold: true

                                color: "#68786E"
                            }


                            Text {
                                Layout.fillWidth: true

                                text:
                                    page.customer &&
                                    page.customer.address !== ""
                                    ? page.customer.address
                                    : "–"

                                font.pixelSize: 16

                                color: "#15241C"

                                wrapMode:
                                    Text.WordWrap
                            }
                        }
                    }
                }


                // =========================================
                // WORK ORDERS HEADER
                // =========================================

                Text {
                    Layout.topMargin: 8

                    text:
                        "Arbetsordrar"

                    font.pixelSize: 19
                    font.bold: true

                    color: "#15241C"
                }


                BusyIndicator {
                    visible:
                        customerService
                            .workOrdersLoading

                    running:
                        customerService
                            .workOrdersLoading

                    Layout.alignment:
                        Qt.AlignHCenter
                }


                Text {
                    Layout.fillWidth: true

                    visible:
                        !customerService
                            .workOrdersLoading &&
                        customerService
                            .customerWorkOrders
                            .length === 0

                    text:
                        "Kunden har inga arbetsordrar."

                    font.pixelSize: 14

                    color: "#68786E"
                }


                // =========================================
                // CUSTOMER WORK ORDERS
                // =========================================

                Repeater {
                    model:
                        customerService
                            .customerWorkOrders


                    delegate: Rectangle {
                        required property var modelData

                        Layout.fillWidth: true

                        implicitHeight:
                            workOrderColumn
                                .implicitHeight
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
                                id: workOrderColumn

                                Layout.fillWidth: true

                                spacing: 5


                                Text {
                                    Layout.fillWidth: true

                                    text:
                                        modelData.projectName

                                    font.pixelSize: 17
                                    font.bold: true

                                    color: "#15241C"

                                    elide:
                                        Text.ElideRight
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


                                Text {
                                    text:
                                        modelData.status

                                    font.pixelSize: 13
                                    font.bold: true

                                    color: "#174C36"
                                }


                                Text {
                                    visible:
                                        modelData.responsibleName
                                        !== ""

                                    text:
                                        "Ansvarig: "
                                        + modelData
                                              .responsibleName

                                    font.pixelSize: 12

                                    color: "#68786E"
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
                                page.workOrderRequested(
                                    modelData
                                )
                            }
                        }
                    }
                }


                Item {
                    Layout.preferredHeight: 30
                }
            }
        }
    }


    Component.onCompleted: {

        customerService
            .clearCustomerWorkOrders()


        if (page.customer) {
            customerService
                .loadCustomerWorkOrders(
                    page.customer.id
                )
        }
    }
}
