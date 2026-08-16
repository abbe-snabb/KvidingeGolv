import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal addRequested()
    signal editRequested(var material)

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
                spacing: 2


                Text {
                    Layout.fillWidth: true

                    text: "Material"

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


            Button {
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
            Layout.fillWidth: true

            text:
                authManager.currentRole === "owner"
                ? "Material, antal och kostnader"
                : "Material som används på arbetsordern"

            color: "#68786E"

            font.pixelSize: 14
        }


        BusyIndicator {
            visible:
                materialService.loading

            running:
                materialService.loading

            Layout.alignment:
                Qt.AlignHCenter
        }


        Text {
            Layout.fillWidth: true

            visible:
                materialService.errorMessage
                !== ""

            text:
                materialService.errorMessage

            color: "#B3261E"

            wrapMode:
                Text.WordWrap
        }


        Text {
            visible:
                !materialService.loading &&
                materialService.materials.length
                    === 0

            Layout.alignment:
                Qt.AlignHCenter

            Layout.topMargin: 30

            text:
                "Inget material registrerat."

            color: "#68786E"
        }


        ListView {
            id: materialList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model:
                materialService.materials


            delegate: Rectangle {
                required property var modelData

                width:
                    materialList.width

                height:
                    materialColumn.implicitHeight
                    + 32

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"


                ColumnLayout {
                    id: materialColumn

                    anchors.left:
                        parent.left

                    anchors.right:
                        parent.right

                    anchors.top:
                        parent.top

                    anchors.margins: 16

                    spacing: 7


                    RowLayout {
                        Layout.fillWidth: true


                        Text {
                            Layout.fillWidth: true

                            text:
                                modelData.material

                            font.pixelSize: 17
                            font.bold: true

                            color: "#15241C"
                        }


                        Button {
                            text: "Redigera"

                            onClicked: {
                                page.editRequested(
                                    modelData
                                )
                            }
                        }
                    }


                    Text {
                        text:
                            "Antal: "
                            + modelData.quantity
                            + (
                                modelData.unit !== ""
                                ? " " + modelData.unit
                                : ""
                            )

                        font.pixelSize: 14

                        color: "#53665A"
                    }


                    RowLayout {
                        Layout.fillWidth: true

                        visible:
                            authManager.currentRole
                            === "owner"


                        Text {
                            Layout.fillWidth: true

                            text:
                                modelData.unitPrice !== ""
                                ? "À-pris: "
                                  + modelData.unitPrice
                                  + " kr"
                                : "À-pris: –"

                            font.pixelSize: 13

                            color: "#68786E"
                        }


                        Text {
                            text:
                                modelData.totalPrice !== ""
                                ? modelData.totalPrice
                                  + " kr"
                                : "–"

                            font.pixelSize: 15
                            font.bold: true

                            color: "#15241C"
                        }
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        materialService.loadMaterials(
            page.workOrderId
        )
    }
}
