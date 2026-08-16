import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal created()

    property string localError: ""


    Connections {
        target:
            customerService


        function onCustomerCreated() {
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

                enabled:
                    !customerService.saving

                onClicked: {
                    page.backRequested()
                }
            }


            Text {
                Layout.fillWidth: true

                text: "Ny kund"

                font.pixelSize: 24
                font.bold: true

                color: "#15241C"
            }
        }


        // =================================================
        // FORM
        // =================================================

        ScrollView {
            id: scrollView

            Layout.fillWidth: true
            Layout.fillHeight: true

            clip: true


            ColumnLayout {
                width:
                    scrollView.availableWidth

                spacing: 12


                // -----------------------------------------
                // NAME
                // -----------------------------------------

                Text {
                    text: "Kundnamn *"

                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: nameField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Anderssons Fastigheter AB"
                }


                // -----------------------------------------
                // CONTACT
                // -----------------------------------------

                Text {
                    text: "Kontaktperson"

                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: contactField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "För- och efternamn"
                }


                // -----------------------------------------
                // PHONE
                // -----------------------------------------

                Text {
                    text: "Telefon"

                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: phoneField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. 070-123 45 67"

                    inputMethodHints:
                        Qt.ImhDialableCharactersOnly
                }


                // -----------------------------------------
                // EMAIL
                // -----------------------------------------

                Text {
                    text: "E-post"

                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: emailField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "namn@foretag.se"

                    inputMethodHints:
                        Qt.ImhEmailCharactersOnly
                }


                // -----------------------------------------
                // ADDRESS
                // -----------------------------------------

                Text {
                    text: "Adress"

                    font.bold: true

                    color: "#26382E"
                }


                TextField {
                    id: addressField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Kundens adress"
                }


                // -----------------------------------------
                // ERROR
                // -----------------------------------------

                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        customerService
                            .saveErrorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : customerService
                              .saveErrorMessage

                    color: "#B3261E"

                    font.pixelSize: 13

                    wrapMode:
                        Text.WordWrap
                }


                // -----------------------------------------
                // SAVE
                // -----------------------------------------

                Button {
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 12
                    Layout.bottomMargin: 30

                    enabled:
                        !customerService.saving

                    text:
                        customerService.saving
                        ? "Sparar..."
                        : "Skapa kund"


                    contentItem: Text {
                        text:
                            saveButton.text

                        color: "white"

                        font.pixelSize: 16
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
                            : saveButton.down
                                ? "#1C2D22"
                                : "#174C36"
                    }


                    onClicked: {
                        page.localError = ""


                        if (
                            nameField.text
                                .trim() === ""
                        ) {
                            page.localError =
                                "Kundnamn måste anges."

                            return
                        }


                        customerService
                            .createCustomer(
                                nameField.text,
                                contactField.text,
                                phoneField.text,
                                emailField.text,
                                addressField.text
                            )
                    }
                }
            }
        }
    }


    Component.onCompleted: {
        customerService
            .clearSaveErrorMessage()
    }
}
