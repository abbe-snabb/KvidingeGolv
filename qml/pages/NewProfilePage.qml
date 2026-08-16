import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal created()

    property string localError: ""

    Connections {
        target: userService

        function onUserCreated() {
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


        // HEADER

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
                text: "Ny användare"

                Layout.fillWidth: true

                font.pixelSize: 26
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
                width: scrollView.availableWidth

                spacing: 12


                Text {
                    text: "Namn *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                TextField {
                    id: nameField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Tim Andersen"
                }


                Text {
                    text: "Användarnamn *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                TextField {
                    id: usernameField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. tim"
                }


                Text {
                    text: "Lösenord *"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                TextField {
                    id: passwordField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ange lösenord"

                    echoMode:
                        TextInput.Password
                }


                Text {
                    text: "E-post"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                TextField {
                    id: emailField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Personens riktiga e-post"

                    inputMethodHints:
                        Qt.ImhEmailCharactersOnly
                }


                Text {
                    text: "Befattning"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                TextField {
                    id: jobTitleField

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    placeholderText:
                        "Ex. Golvläggare"
                }


                Text {
                    text: "Roll"

                    font.pixelSize: 14
                    font.bold: true

                    color: "#26382E"
                }

                ComboBox {
                    id: roleCombo

                    Layout.fillWidth: true
                    Layout.preferredHeight: 52

                    model: [
                        "Anställd",
                        "Owner"
                    ]
                }


                Text {
                    Layout.fillWidth: true

                    visible:
                        page.localError !== "" ||
                        userService.errorMessage !== ""

                    text:
                        page.localError !== ""
                        ? page.localError
                        : userService.errorMessage

                    color: "#B3261E"

                    font.pixelSize: 13

                    wrapMode:
                        Text.WordWrap
                }


                Button {
                    id: saveButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 56

                    Layout.topMargin: 12
                    Layout.bottomMargin: 30

                    enabled:
                        !userService.saving

                    text:
                        userService.saving
                        ? "Skapar..."
                        : "Skapa användare"


                    contentItem: Text {
                        text: saveButton.text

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
                            nameField.text.trim() === "" ||
                            usernameField.text.trim() === "" ||
                            passwordField.text === ""
                        ) {
                            page.localError =
                                "Namn, användarnamn och lösenord måste anges."

                            return
                        }


                        const role =
                            roleCombo.currentIndex === 1
                            ? "owner"
                            : "user"


                        userService.createUser(
                            nameField.text,
                            usernameField.text,
                            passwordField.text,
                            emailField.text,
                            jobTitleField.text,
                            role
                        )
                    }
                }
            }
        }
    }
}
