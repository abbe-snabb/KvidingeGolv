import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal created()

    property int workOrderId: 0

    property string localError: ""


    Connections {
        target: materialService

        function onMaterialCreated() {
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
                    !materialService.saving

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                Layout.fillWidth: true

                text: "Lägg till material"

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
                    text: "Material *"
                    font.bold: true
                }


                TextField {
                    id: materialField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Lim"
                }


                Text {
                    text: "Antal *"
                    font.bold: true
                }


                TextField {
                    id: quantityField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    text: "1"

                    placeholderText:
                        "Ex. 3"
                }


                Text {
                    text: "Enhet"
                    font.bold: true
                }


                TextField {
                    id: unitField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. st, m², kg, l"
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

                    placeholderText:
                        "Ex. 250"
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
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 12

                    enabled:
                        !materialService.saving

                    text:
                        materialService.saving
                        ? "Sparar..."
                        : "Lägg till material"


                    contentItem: Text {
                        text:
                            saveButton.text

                        color: "white"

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
                            : "#174C36"
                    }


                    onClicked: {
                        page.localError = ""


                        if (
                            materialField.text
                                .trim() === ""
                        ) {
                            page.localError =
                                "Material måste anges."

                            return
                        }


                        materialService.createMaterial(
                            page.workOrderId,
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
}
