import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

Item {
    id: page

    signal backRequested()
    signal createProfileRequested()

    // Används när owner väljer en person att ta bort
    property int employeeToDelete: -1
    property string employeeNameToDelete: ""

    // -------------------------------------------------
    // LYSSNA PÅ USERSERVICE
    // -------------------------------------------------

    Connections {
        target: userService

        function onUserDeleted() {
            deleteDialog.close()

            page.employeeToDelete = -1
            page.employeeNameToDelete = ""

            // Uppdatera personallistan efter radering
            workOrderService.loadEmployees()
        }
    }


    // -------------------------------------------------
    // BAKGRUND
    // -------------------------------------------------

    Rectangle {
        anchors.fill: parent
        color: "#F6F8F5"
    }


    // -------------------------------------------------
    // HUVUDLAYOUT
    // -------------------------------------------------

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
                text: "Personal"

                Layout.fillWidth: true

                font.pixelSize: 26
                font.bold: true

                color: "#15241C"
            }


            // Endast owner får skapa nya användare
            Button {
                id: addProfileButton

                visible:
                    authManager.currentRole === "owner"

                text: "+"

                Layout.preferredWidth: 48
                Layout.preferredHeight: 48

                font.pixelSize: 24

                onClicked: {
                    page.createProfileRequested()
                }
            }
        }


        // -------------------------------------------------
        // UNDERRUBRIK
        // -------------------------------------------------

        Text {
            Layout.fillWidth: true

            text:
                authManager.currentRole === "owner"
                ? "Hantera företagets personal och användarkonton"
                : "Företagets personal"

            color: "#68786E"

            font.pixelSize: 14
        }


        // -------------------------------------------------
        // TOM PERSONALLISTA
        // -------------------------------------------------

        Text {
            visible:
                workOrderService.employees.length === 0

            Layout.alignment: Qt.AlignHCenter
            Layout.topMargin: 30

            text: "Ingen personal hittades."

            color: "#68786E"

            font.pixelSize: 15
        }


        // -------------------------------------------------
        // PERSONALLISTA
        // -------------------------------------------------

        ListView {
            id: personnelList

            Layout.fillWidth: true
            Layout.fillHeight: true

            spacing: 12

            clip: true

            model: workOrderService.employees


            delegate: Rectangle {
                required property var modelData

                width: personnelList.width
                height: 110

                radius: 12

                color: "#FFFFFF"

                border.width: 1
                border.color: "#DCE7DF"


                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    spacing: 12


                    // -----------------------------------------
                    // PERSONINFORMATION
                    // -----------------------------------------

                    ColumnLayout {
                        Layout.fillWidth: true

                        spacing: 6


                        Text {
                            text: modelData.name

                            font.pixelSize: 18
                            font.bold: true

                            color: "#15241C"
                        }


                        Text {
                            visible:
                                modelData.jobTitle !== ""

                            text:
                                modelData.jobTitle

                            font.pixelSize: 14

                            color: "#53665A"
                        }


                        Text {
                            visible:
                                modelData.email !== ""

                            text:
                                modelData.email

                            font.pixelSize: 13

                            color: "#68786E"

                            elide: Text.ElideRight

                            Layout.fillWidth: true
                        }
                    }


                    // -----------------------------------------
                    // DELETE-KNAPP
                    // ENDAST OWNER SER DEN
                    // -----------------------------------------

                    Button {
                        id: deleteButton

                        visible:
                            authManager.currentRole === "owner"

                        text: "Ta bort"

                        Layout.preferredHeight: 40


                        contentItem: Text {
                            text: deleteButton.text

                            color: "#B3261E"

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
                                deleteButton.down
                                ? "#F5D8D6"
                                : "#FFF5F4"

                            border.width: 1
                            border.color: "#E7AAA6"
                        }


                        onClicked: {
                            page.employeeToDelete =
                                modelData.id

                            page.employeeNameToDelete =
                                modelData.name

                            deleteDialog.open()
                        }
                    }
                }
            }
        }
    }


    // -------------------------------------------------
    // BEKRÄFTELSEDIALOG FÖR RADERING
    // -------------------------------------------------

    Dialog {
        id: deleteDialog

        anchors.centerIn: parent

        width:
            Math.min(
                parent.width - 40,
                340
            )

        modal: true

        title: "Ta bort användare"

        standardButtons: Dialog.NoButton


        background: Rectangle {
            radius: 12
            color: "#FFFFFF"

            border.width: 1
            border.color: "#DCE7DF"
        }


        contentItem: ColumnLayout {
            spacing: 18


            Text {
                Layout.fillWidth: true

                text:
                    "Är du säker på att du vill ta bort "
                    + page.employeeNameToDelete
                    + "?"

                wrapMode: Text.WordWrap

                font.pixelSize: 15
                font.bold: true

                color: "#15241C"
            }


            Text {
                Layout.fillWidth: true

                text:
                    "Användarkontot och personalposten kommer att tas bort."

                wrapMode: Text.WordWrap

                font.pixelSize: 13

                color: "#68786E"
            }


            // -----------------------------------------
            // FEL FRÅN USERSERVICE
            // -----------------------------------------

            Text {
                Layout.fillWidth: true

                visible:
                    userService.errorMessage !== ""

                text:
                    userService.errorMessage

                color: "#B3261E"

                font.pixelSize: 13

                wrapMode: Text.WordWrap
            }


            // -----------------------------------------
            // DIALOGKNAPPAR
            // -----------------------------------------

            RowLayout {
                Layout.fillWidth: true

                spacing: 10


                // AVBRYT
                Button {
                    id: cancelDeleteButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 46

                    enabled:
                        !userService.deleting

                    text: "Avbryt"


                    contentItem: Text {
                        text:
                            cancelDeleteButton.text

                        color: "#174C36"

                        font.pixelSize: 14
                        font.bold: true

                        horizontalAlignment:
                            Text.AlignHCenter

                        verticalAlignment:
                            Text.AlignVCenter
                    }


                    background: Rectangle {
                        radius: 8

                        color:
                            cancelDeleteButton.down
                            ? "#E1E5E2"
                            : "#F1F3F1"

                        border.width: 1
                        border.color: "#D7DCD8"
                    }


                    onClicked: {
                        deleteDialog.close()

                        page.employeeToDelete = -1
                        page.employeeNameToDelete = ""
                    }
                }


                // BEKRÄFTA DELETE
                Button {
                    id: confirmDeleteButton

                    Layout.fillWidth: true
                    Layout.preferredHeight: 46

                    enabled:
                        !userService.deleting

                    text:
                        userService.deleting
                        ? "Tar bort..."
                        : "Ta bort"


                    contentItem: Text {
                        text:
                            confirmDeleteButton.text

                        color: "white"

                        font.pixelSize: 14
                        font.bold: true

                        horizontalAlignment:
                            Text.AlignHCenter

                        verticalAlignment:
                            Text.AlignVCenter
                    }


                    background: Rectangle {
                        radius: 8

                        color:
                            !confirmDeleteButton.enabled
                            ? "#A86C68"
                            : confirmDeleteButton.down
                                ? "#781C18"
                                : "#B3261E"
                    }


                    onClicked: {
                        if (
                            page.employeeToDelete <= 0
                        ) {
                            return
                        }

                        userService.deleteUser(
                            page.employeeToDelete
                        )
                    }
                }
            }
        }
    }


    // -------------------------------------------------
    // NÄR SIDAN ÖPPNAS
    // -------------------------------------------------

    Component.onCompleted: {
        workOrderService.loadEmployees()
    }
}
