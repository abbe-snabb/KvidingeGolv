import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()

    signal editRequested(
        var workOrder
    )

    signal timeReportsRequested()

    signal materialsRequested()

    signal photosRequested()

    signal signaturesRequested()


    property var workOrder: null


    Connections {
        target: workOrderService


        function onWorkOrderUpdated() {
            if (
                page.workOrder &&
                authManager.currentRole
                    === "owner"
            ) {
                workOrderService
                    .loadWorkOrderFinancials(
                        page.workOrder.id
                    )
            }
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
                    page.workOrder
                    ? page.workOrder.projectName
                    : "Arbetsorder"

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"

                elide:
                    Text.ElideRight
            }


            Button {
                id: editButton

                visible:
                    authManager.currentRole
                    === "owner"

                text:
                    "Redigera"

                Layout.preferredHeight: 42


                onClicked: {
                    if (!page.workOrder)
                        return


                    page.editRequested(
                        page.workOrder
                    )
                }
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

                spacing: 14


                // =========================================
                // STATUS
                // =========================================

                Rectangle {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    radius: 10

                    color: "#EAF3ED"


                    Text {
                        anchors.centerIn: parent

                        text:
                            page.workOrder
                            ? page.workOrder.status
                            : ""

                        font.pixelSize: 15
                        font.bold: true

                        color: "#174C36"
                    }
                }


                // =========================================
                // INFORMATION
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

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top

                        anchors.margins: 16

                        spacing: 10


                        Text {
                            text: "Information"

                            font.pixelSize: 17
                            font.bold: true

                            color: "#174C36"
                        }


                        Text {
                            text:
                                "Kund"

                            font.pixelSize: 12
                            font.bold: true

                            color: "#68786E"
                        }


                        Text {
                            Layout.fillWidth: true

                            text:
                                page.workOrder
                                ? page.workOrder.customerName
                                : ""

                            font.pixelSize: 16

                            color: "#15241C"
                        }


                        Text {
                            text: "Adress"

                            font.pixelSize: 12
                            font.bold: true

                            color: "#68786E"
                        }


                        Text {
                            Layout.fillWidth: true

                            text:
                                page.workOrder &&
                                page.workOrder.address !== ""
                                ? page.workOrder.address
                                : "Ingen adress angiven"

                            font.pixelSize: 16

                            color: "#15241C"

                            wrapMode:
                                Text.WordWrap
                        }


                        Text {
                            text: "Ansvarig"

                            font.pixelSize: 12
                            font.bold: true

                            color: "#68786E"
                        }


                        Text {
                            Layout.fillWidth: true

                            text:
                                page.workOrder &&
                                page.workOrder.responsibleName !== ""
                                ? page.workOrder.responsibleName
                                : "Ingen ansvarig"

                            font.pixelSize: 16

                            color: "#15241C"
                        }


                        RowLayout {
                            Layout.fillWidth: true

                            spacing: 20


                            ColumnLayout {
                                Layout.fillWidth: true


                                Text {
                                    text: "Startdatum"

                                    font.pixelSize: 12
                                    font.bold: true

                                    color: "#68786E"
                                }


                                Text {
                                    text:
                                        page.workOrder &&
                                        page.workOrder.startDate !== ""
                                        ? page.workOrder.startDate
                                        : "-"
                                }
                            }


                            ColumnLayout {
                                Layout.fillWidth: true


                                Text {
                                    text: "Slutdatum"

                                    font.pixelSize: 12
                                    font.bold: true

                                    color: "#68786E"
                                }


                                Text {
                                    text:
                                        page.workOrder &&
                                        page.workOrder.endDate !== ""
                                        ? page.workOrder.endDate
                                        : "-"
                                }
                            }
                        }


                        Text {
                            text:
                                "Beskrivning"

                            font.pixelSize: 12
                            font.bold: true

                            color: "#68786E"
                        }


                        Text {
                            Layout.fillWidth: true

                            text:
                                page.workOrder &&
                                page.workOrder.description !== ""
                                ? page.workOrder.description
                                : "Ingen beskrivning angiven."

                            font.pixelSize: 15

                            color: "#26382E"

                            wrapMode:
                                Text.WordWrap
                        }
                    }
                }


                // =========================================
                // ARBETSORDERNS MODULER
                // =========================================

                Text {
                    Layout.topMargin: 4

                    text:
                        "Arbetsorder"

                    font.pixelSize: 19
                    font.bold: true

                    color: "#15241C"
                }


                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text:
                        "Tidrapporter  ›"

                    onClicked: {
                        page.timeReportsRequested()
                    }
                }


                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text:
                        "Material  ›"

                    onClicked: {
                        page.materialsRequested()
                    }
                }


                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text:
                        "Fotodokumentation  ›"

                    onClicked: {
                        page.photosRequested()
                    }
                }


                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 58

                    text:
                        "Kundsignering  ›"

                    onClicked: {
                        page.signaturesRequested()
                    }
                }


                // =========================================
                // OWNER FINANCIALS
                // =========================================

                Rectangle {
                    Layout.fillWidth: true

                    Layout.topMargin: 8

                    implicitHeight:
                        ownerFinancialColumn
                            .implicitHeight
                        + 32


                    visible:
                        authManager.currentRole
                        === "owner"


                    radius: 10

                    color: "#EAF3ED"


                    ColumnLayout {
                        id: ownerFinancialColumn

                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top

                        anchors.margins: 16

                        spacing: 10


                        Text {
                            text: "Ekonomi"

                            font.pixelSize: 16
                            font.bold: true

                            color: "#174C36"
                        }


                        BusyIndicator {
                            visible:
                                workOrderService
                                    .financialsLoading

                            running:
                                workOrderService
                                    .financialsLoading

                            Layout.alignment:
                                Qt.AlignHCenter
                        }


                        RowLayout {
                            Layout.fillWidth: true

                            visible:
                                !workOrderService
                                    .financialsLoading


                            Text {
                                Layout.fillWidth: true

                                text:
                                    "Offertbelopp"

                                color: "#53665A"
                            }


                            Text {
                                text:
                                    workOrderService
                                        .selectedQuoteAmount
                                    !== ""
                                    ? workOrderService
                                          .selectedQuoteAmount
                                      + " kr"
                                    : "-"

                                font.bold: true
                            }
                        }


                        RowLayout {
                            Layout.fillWidth: true

                            visible:
                                !workOrderService
                                    .financialsLoading


                            Text {
                                Layout.fillWidth: true

                                text:
                                    "Totalkostnad"

                                color: "#53665A"
                            }


                            Text {
                                text:
                                    workOrderService
                                        .selectedTotalCost
                                    !== ""
                                    ? workOrderService
                                          .selectedTotalCost
                                      + " kr"
                                    : "-"

                                font.bold: true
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
        workOrderService
            .clearWorkOrderFinancials()


        if (
            page.workOrder &&
            authManager.currentRole
                === "owner"
        ) {
            workOrderService
                .loadWorkOrderFinancials(
                    page.workOrder.id
                )
        }
    }
}
