import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

import "../Theme.js" as Theme


Item {
    id: page

    signal workOrdersRequested()
    signal timeReportingRequested()
    signal customersRequested()
    signal personnelRequested()


    Rectangle {
        anchors.fill: parent

        color:
            Theme.background
    }


    // =====================================================
    // GREEN HEADER
    // =====================================================

    Rectangle {
        id: headerBackground

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top

        height: 245

        color:
            Theme.primary


        // ---------------------------------------------
        // DECORATIVE SHAPE
        // ---------------------------------------------

        Rectangle {
            width: 220
            height: 220

            radius: 110

            anchors.right: parent.right
            anchors.rightMargin: -110

            anchors.top: parent.top
            anchors.topMargin: -85

            color: "#0FFFFFFF"
        }
    }


    // =====================================================
    // CONTENT
    // =====================================================

    ScrollView {
        anchors.fill: parent

        clip: true


        ColumnLayout {
            width:
                page.width

            spacing: 0


            // =================================================
            // HEADER CONTENT
            // =================================================

            Item {
                Layout.fillWidth: true
                Layout.preferredHeight: 245


                ColumnLayout {
                    anchors.fill: parent

                    anchors.leftMargin: 22
                    anchors.rightMargin: 22
                    anchors.topMargin: 24
                    anchors.bottomMargin: 24

                    spacing: 10


                    // -----------------------------------------
                    // TOP ROW
                    // -----------------------------------------

                    RowLayout {
                        Layout.fillWidth: true


                        Rectangle {
                            width: 150
                            height: 72

                            radius:
                                Theme.radiusMedium

                            color:
                                Theme.surface


                            Image {
                                id: homeLogo

                                anchors.fill: parent
                                anchors.margins: 9

                                source:
                                    "../../assets/kvidingegolv_logo.png"

                                fillMode:
                                    Image.PreserveAspectFit

                                smooth: true
                            }


                            Text {
                                anchors.centerIn: parent

                                visible:
                                    homeLogo.status
                                    !== Image.Ready

                                text:
                                    "KVIDINGE GOLV"

                                font.pixelSize: 16
                                font.bold: true

                                color:
                                    Theme.primary
                            }
                        }


                        Item {
                            Layout.fillWidth: true
                        }


                        Button {
                            id: logoutButton

                            text:
                                "Logga ut"

                            Layout.preferredHeight: 40


                            contentItem: Text {
                                text:
                                    logoutButton.text

                                color:
                                    Theme.textOnGreen

                                font.pixelSize: 13
                                font.bold: true

                                horizontalAlignment:
                                    Text.AlignHCenter

                                verticalAlignment:
                                    Text.AlignVCenter
                            }


                            background: Rectangle {
                                radius:
                                    Theme.radiusSmall

                                color:
                                    logoutButton.down
                                    ? "#22FFFFFF"
                                    : "#14FFFFFF"

                                border.width: 1

                                border.color:
                                    "#35FFFFFF"
                            }


                            onClicked: {

                                authManager.logout()
                            }
                        }
                    }


                    Item {
                        Layout.preferredHeight: 10
                    }


                    Text {
                        Layout.fillWidth: true

                        text:
                            "Hej, "
                            + authManager.currentName

                        font.pixelSize: 25
                        font.bold: true

                        color:
                            Theme.textOnGreen

                        elide:
                            Text.ElideRight
                    }


                    RowLayout {
                        spacing: 8


                        Rectangle {
                            implicitWidth:
                                roleText.implicitWidth + 22

                            implicitHeight: 29

                            radius: 15

                            color:
                                "#18FFFFFF"

                            border.width: 1

                            border.color:
                                "#30FFFFFF"


                            Text {
                                id: roleText

                                anchors.centerIn: parent

                                text:
                                    authManager.currentRole === "owner"
                                    ? "OWNER"
                                    : "ANSTÄLLD"

                                font.pixelSize: 10
                                font.bold: true

                                font.letterSpacing: 1

                                color:
                                    Theme.textOnGreen
                            }
                        }


                        Text {
                            text:
                                "Kvidinge Golv"

                            font.pixelSize: 13

                            color:
                                "#CDE0D4"
                        }
                    }
                }
            }


            // =================================================
            // WHITE CONTENT AREA
            // =================================================

            Rectangle {
                Layout.fillWidth: true

                implicitHeight:
                    menuColumn.implicitHeight + 50

                radius:
                    Theme.radiusXLarge

                color:
                    Theme.background

                Layout.topMargin: -18


                ColumnLayout {
                    id: menuColumn

                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.top: parent.top

                    anchors.leftMargin: 20
                    anchors.rightMargin: 20
                    anchors.topMargin: 27

                    spacing: 13


                    // -----------------------------------------
                    // TITLE
                    // -----------------------------------------

                    Text {
                        Layout.fillWidth: true

                        text:
                            "Översikt"

                        font.pixelSize: 21
                        font.bold: true

                        color:
                            Theme.text
                    }


                    Text {
                        Layout.fillWidth: true

                        text:
                            "Vad vill du göra?"

                        font.pixelSize: 14

                        color:
                            Theme.textSecondary

                        Layout.bottomMargin: 5
                    }


                    // =========================================
                    // ARBETSORDRAR
                    // =========================================

                    Button {
                        id: workOrdersButton

                        Layout.fillWidth: true
                        Layout.preferredHeight: 84

                        onClicked: {
                            page.workOrdersRequested()
                        }


                        background: Rectangle {
                            radius:
                                Theme.radiusLarge

                            color:
                                workOrdersButton.down
                                ? Theme.greenSurface
                                : Theme.surface

                            border.width: 1

                            border.color:
                                Theme.border
                        }


                        contentItem: RowLayout {
                            spacing: 14


                            Rectangle {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48

                                radius: 24

                                color:
                                    Theme.accentSoft


                                Text {
                                    anchors.centerIn: parent

                                    text: "A"

                                    font.pixelSize: 18
                                    font.bold: true

                                    color:
                                        Theme.primary
                                }
                            }


                            ColumnLayout {
                                Layout.fillWidth: true

                                spacing: 3


                                Text {
                                    text:
                                        "Arbetsordrar"

                                    font.pixelSize: 17
                                    font.bold: true

                                    color:
                                        Theme.text
                                }


                                Text {
                                    text:
                                        "Projekt, material och dokumentation"

                                    font.pixelSize: 12

                                    color:
                                        Theme.textSecondary
                                }
                            }


                            Text {
                                text:
                                    "›"

                                font.pixelSize: 28

                                color:
                                    Theme.textMuted
                            }
                        }
                    }


                    // =========================================
                    // TIME REPORTING
                    // =========================================

                    Button {
                        id: timeButton

                        Layout.fillWidth: true
                        Layout.preferredHeight: 84

                        onClicked: {
                            page.timeReportingRequested()
                        }


                        background: Rectangle {
                            radius:
                                Theme.radiusLarge

                            color:
                                timeButton.down
                                ? Theme.greenSurface
                                : Theme.surface

                            border.width: 1

                            border.color:
                                Theme.border
                        }


                        contentItem: RowLayout {
                            spacing: 14


                            Rectangle {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48

                                radius: 24

                                color:
                                    Theme.accentSoft


                                Text {
                                    anchors.centerIn: parent

                                    text: "T"

                                    font.pixelSize: 18
                                    font.bold: true

                                    color:
                                        Theme.primary
                                }
                            }


                            ColumnLayout {
                                Layout.fillWidth: true

                                spacing: 3


                                Text {
                                    text:
                                        "Tidrapportering"

                                    font.pixelSize: 17
                                    font.bold: true

                                    color:
                                        Theme.text
                                }


                                Text {
                                    text:
                                        authManager.currentRole === "owner"
                                        ? "Se personalens rapporterade tid"
                                        : "Rapportera och följ din arbetstid"

                                    font.pixelSize: 12

                                    color:
                                        Theme.textSecondary
                                }
                            }


                            Text {
                                text:
                                    "›"

                                font.pixelSize: 28

                                color:
                                    Theme.textMuted
                            }
                        }
                    }


                    // =========================================
                    // CUSTOMERS
                    // =========================================

                    Button {
                        id: customersButton

                        Layout.fillWidth: true
                        Layout.preferredHeight: 84

                        onClicked: {
                            page.customersRequested()
                        }


                        background: Rectangle {
                            radius:
                                Theme.radiusLarge

                            color:
                                customersButton.down
                                ? Theme.greenSurface
                                : Theme.surface

                            border.width: 1

                            border.color:
                                Theme.border
                        }


                        contentItem: RowLayout {
                            spacing: 14


                            Rectangle {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48

                                radius: 24

                                color:
                                    Theme.accentSoft


                                Text {
                                    anchors.centerIn: parent

                                    text: "K"

                                    font.pixelSize: 18
                                    font.bold: true

                                    color:
                                        Theme.primary
                                }
                            }


                            ColumnLayout {
                                Layout.fillWidth: true

                                spacing: 3


                                Text {
                                    text:
                                        "Kunder"

                                    font.pixelSize: 17
                                    font.bold: true

                                    color:
                                        Theme.text
                                }


                                Text {
                                    text:
                                        "Kontaktuppgifter och kundprojekt"

                                    font.pixelSize: 12

                                    color:
                                        Theme.textSecondary
                                }
                            }


                            Text {
                                text:
                                    "›"

                                font.pixelSize: 28

                                color:
                                    Theme.textMuted
                            }
                        }
                    }


                    // =========================================
                    // PERSONNEL
                    // =========================================

                    Button {
                        id: personnelButton

                        Layout.fillWidth: true
                        Layout.preferredHeight: 84

                        onClicked: {
                            page.personnelRequested()
                        }


                        background: Rectangle {
                            radius:
                                Theme.radiusLarge

                            color:
                                personnelButton.down
                                ? Theme.greenSurface
                                : Theme.surface

                            border.width: 1

                            border.color:
                                Theme.border
                        }


                        contentItem: RowLayout {
                            spacing: 14


                            Rectangle {
                                Layout.preferredWidth: 48
                                Layout.preferredHeight: 48

                                radius: 24

                                color:
                                    Theme.accentSoft


                                Text {
                                    anchors.centerIn: parent

                                    text: "P"

                                    font.pixelSize: 18
                                    font.bold: true

                                    color:
                                        Theme.primary
                                }
                            }


                            ColumnLayout {
                                Layout.fillWidth: true

                                spacing: 3


                                Text {
                                    text:
                                        "Personal"

                                    font.pixelSize: 17
                                    font.bold: true

                                    color:
                                        Theme.text
                                }


                                Text {
                                    text:
                                        authManager.currentRole === "owner"
                                        ? "Personal och användarkonton"
                                        : "Se företagets personal"

                                    font.pixelSize: 12

                                    color:
                                        Theme.textSecondary
                                }
                            }


                            Text {
                                text:
                                    "›"

                                font.pixelSize: 28

                                color:
                                    Theme.textMuted
                            }
                        }
                    }


                    // =========================================
                    // OWNER BADGE
                    // =========================================

                    Rectangle {
                        visible:
                            authManager.currentRole
                            === "owner"

                        Layout.fillWidth: true

                        Layout.topMargin: 5

                        implicitHeight: 52

                        radius:
                            Theme.radiusMedium

                        color:
                            Theme.greenSurface


                        RowLayout {
                            anchors.fill: parent

                            anchors.leftMargin: 14
                            anchors.rightMargin: 14


                            Rectangle {
                                width: 8
                                height: 8

                                radius: 4

                                color:
                                    Theme.accent
                            }


                            Text {
                                Layout.fillWidth: true

                                text:
                                    "Du är inloggad med ägarbehörighet"

                                font.pixelSize: 12
                                font.bold: true

                                color:
                                    Theme.primary
                            }
                        }
                    }


                    Item {
                        Layout.preferredHeight: 20
                    }
                }
            }
        }
    }
}
