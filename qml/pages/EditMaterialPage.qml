import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal updated()

    property var material: null

    property string localError: ""


    Connections {
        target: materialService

        function onMaterialUpdated() {
            page.updated()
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
                    !materialService.saving

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                Layout.fillWidth: true

                text: "Redigera material"

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"
            }
        }


        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true


            ColumnLayout {
                width:
                    scrollView.availableWidth

                spacing: 12


                Text {
                    text: "Material *"
                    font.bold: true
                }


                TextField {
                    id: materialField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                }


                Text {
                    text: "Antal *"
                    font.bold: true
                }


                TextField {
                    id: quantityField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                }


                Text {
                    text: "Enhet"
                    font.bold: true
                }


                TextField {
                    id: unitField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                }


                Text {
                    visible:
                        authManager.currentRole
                        === "owner"

                    text: "À-pris"

                    font.bold: true
                }


                TextField {
                    id: priceField

                    visible:
                        authManager.currentRole
                        === "owner"

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52
                }


                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        materialService
                            .saveErrorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : materialService
                              .saveErrorMessage

                    color: "#B3261E"

                    wrapMode:
                        Text.WordWrap
                }


                Button {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    text:
                        materialService.saving
                        ? "Sparar..."
                        : "Spara ändringar"

                    enabled:
                        !materialService.saving


                    onClicked: {
                        if (!page.material)
                            return


                        materialService.updateMaterial(
                            page.material.id,
                            page.material.workOrderId,
                            materialField.text,
                            quantityField.text,
                            unitField.text,
                            priceField.text
                        )
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        if (!page.material)
            return


        materialField.text =
            page.material.material


        quantityField.text =
            String(
                page.material.quantity
            )


        unitField.text =
            page.material.unit


        priceField.text =
            page.material.unitPrice
    }
}
