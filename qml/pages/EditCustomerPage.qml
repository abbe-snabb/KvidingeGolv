import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()
    signal updated()

    property var customer: null

    property string localError: ""


    function populateFields() {

        if (!page.customer)
            return


        nameField.text =
            page.customer.name ?? ""


        contactField.text =
            page.customer.contactPerson ?? ""


        phoneField.text =
            page.customer.phone ?? ""


        emailField.text =
            page.customer.email ?? ""


        addressField.text =
            page.customer.address ?? ""
    }


    Connections {
        target:
            customerService


        function onCustomerUpdated() {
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

                text: "Redigera kund"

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
                        : "Spara ändringar"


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


                        if (!page.customer) {
                            page.localError =
                                "Ingen kund vald."

                            return
                        }


                        if (
                            nameField.text
                                .trim() === ""
                        ) {
                            page.localError =
                                "Kundnamn måste anges."

                            return
                        }


                        customerService
                            .updateCustomer(
                                page.customer.id,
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


        page.populateFields()
    }
}
