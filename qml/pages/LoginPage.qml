import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts

import "../Theme.js" as Theme


Item {
    id: page

    signal loginSucceeded()

    property string errorMessage: ""


    // =====================================================
    // AUTH EVENTS
    // =====================================================

    Connections {
        target: authManager


        function onLoginSucceeded() {

            page.errorMessage = ""

            usernameField.text = ""

            passwordField.text = ""

            page.loginSucceeded()
        }


        function onLoginFailed(message) {

            page.errorMessage =
                message
        }
    }


    // =====================================================
    // BACKGROUND
    // =====================================================

    Rectangle {
        anchors.fill: parent

        color:
            Theme.background
    }


    // =====================================================
    // GREEN HERO
    // =====================================================

    Rectangle {
        id: hero

        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top

        height:
            Math.max(
                260,
                parent.height * 0.36
            )

        color:
            Theme.primary


        // ---------------------------------------------
        // DECORATIVE CIRCLE 1
        // ---------------------------------------------

        Rectangle {
            width: 230
            height: 230

            radius: 115

            anchors.right: parent.right
            anchors.rightMargin: -90

            anchors.top: parent.top
            anchors.topMargin: -100

            color: "#12FFFFFF"
        }


        // ---------------------------------------------
        // DECORATIVE CIRCLE 2
        // ---------------------------------------------

        Rectangle {
            width: 180
            height: 180

            radius: 90

            anchors.left: parent.left
            anchors.leftMargin: -100

            anchors.bottom: parent.bottom
            anchors.bottomMargin: -80

            color: "#0FFFFFFF"
        }


        // ---------------------------------------------
        // LOGO CARD
        // ---------------------------------------------

        Rectangle {
            id: logoCard

            width:
                Math.min(
                    260,
                    parent.width - 80
                )

            height: 132

            radius:
                Theme.radiusLarge

            anchors.horizontalCenter:
                parent.horizontalCenter

            anchors.verticalCenter:
                parent.verticalCenter

            color:
                Theme.surface


            Image {
                id: logoImage

                anchors.fill: parent
                anchors.margins: 18

                source:
                    "../../assets/kvidingegolv_logo.png"

                fillMode:
                    Image.PreserveAspectFit

                asynchronous: true

                smooth: true
            }


            // Fallback om loggan inte finns ännu.
            Column {
                anchors.centerIn: parent

                visible:
                    logoImage.status
                    !== Image.Ready

                spacing: 2


                Text {
                    anchors.horizontalCenter:
                        parent.horizontalCenter

                    text:
                        "KVIDINGE"

                    font.pixelSize: 25
                    font.bold: true

                    color:
                        Theme.primary
                }


                Text {
                    anchors.horizontalCenter:
                        parent.horizontalCenter

                    text:
                        "GOLV"

                    font.pixelSize: 34
                    font.bold: true

                    color:
                        Theme.primaryDark
                }
            }
        }
    }


    // =====================================================
    // LOGIN CARD
    // =====================================================

    Rectangle {
        id: loginCard

        anchors.left:
            parent.left

        anchors.right:
            parent.right

        anchors.top:
            hero.bottom

        anchors.bottom:
            parent.bottom

        anchors.leftMargin: 18
        anchors.rightMargin: 18

        anchors.topMargin: -22

        radius:
            Theme.radiusXLarge

        color:
            Theme.surface

        border.width: 1

        border.color:
            Theme.border


        ColumnLayout {
            anchors.fill: parent

            anchors.leftMargin: 24
            anchors.rightMargin: 24
            anchors.topMargin: 28
            anchors.bottomMargin: 24

            spacing: 14


            // ---------------------------------------------
            // TITLE
            // ---------------------------------------------

            Text {
                Layout.fillWidth: true

                text:
                    "Välkommen"

                font.pixelSize: 27
                font.bold: true

                color:
                    Theme.text
            }


            Text {
                Layout.fillWidth: true

                text:
                    "Logga in för att fortsätta till Kvidinge Golv."

                font.pixelSize: 14

                color:
                    Theme.textSecondary

                wrapMode:
                    Text.WordWrap

                Layout.bottomMargin: 8
            }


            // ---------------------------------------------
            // USERNAME LABEL
            // ---------------------------------------------

            Text {
                text:
                    "Användarnamn"

                font.pixelSize: 13
                font.bold: true

                color:
                    Theme.text
            }


            // ---------------------------------------------
            // USERNAME
            // ---------------------------------------------

            TextField {
                id: usernameField

                Layout.fillWidth: true
                Layout.preferredHeight: 54

                placeholderText:
                    "Användarnamn"

                font.pixelSize: 15

                color:
                    Theme.text

                placeholderTextColor:
                    Theme.textMuted

                leftPadding: 16
                rightPadding: 16


                background: Rectangle {
                    radius:
                        Theme.radiusMedium

                    color:
                        usernameField.activeFocus
                        ? "#F7FAF8"
                        : Theme.surfaceSoft

                    border.width:
                        usernameField.activeFocus
                        ? 2
                        : 1

                    border.color:
                        usernameField.activeFocus
                        ? Theme.accent
                        : Theme.border
                }


                Keys.onReturnPressed: {

                    passwordField
                        .forceActiveFocus()
                }
            }


            // ---------------------------------------------
            // PASSWORD LABEL
            // ---------------------------------------------

            Text {
                text:
                    "Lösenord"

                font.pixelSize: 13
                font.bold: true

                color:
                    Theme.text

                Layout.topMargin: 3
            }


            // ---------------------------------------------
            // PASSWORD
            // ---------------------------------------------

            TextField {
                id: passwordField

                Layout.fillWidth: true
                Layout.preferredHeight: 54

                placeholderText:
                    "Lösenord"

                echoMode:
                    TextInput.Password

                font.pixelSize: 15

                color:
                    Theme.text

                placeholderTextColor:
                    Theme.textMuted

                leftPadding: 16
                rightPadding: 16


                background: Rectangle {
                    radius:
                        Theme.radiusMedium

                    color:
                        passwordField.activeFocus
                        ? "#F7FAF8"
                        : Theme.surfaceSoft

                    border.width:
                        passwordField.activeFocus
                        ? 2
                        : 1

                    border.color:
                        passwordField.activeFocus
                        ? Theme.accent
                        : Theme.border
                }


                Keys.onReturnPressed: {

                    loginButton.clicked()
                }
            }


            // ---------------------------------------------
            // ERROR
            // ---------------------------------------------

            Rectangle {
                Layout.fillWidth: true

                visible:
                    page.errorMessage !== ""

                implicitHeight:
                    errorText.implicitHeight + 22

                radius:
                    Theme.radiusMedium

                color:
                    Theme.dangerSoft


                Text {
                    id: errorText

                    anchors.fill: parent
                    anchors.margins: 11

                    text:
                        page.errorMessage

                    color:
                        Theme.danger

                    font.pixelSize: 13

                    wrapMode:
                        Text.WordWrap
                }
            }


            // ---------------------------------------------
            // LOGIN
            // ---------------------------------------------

            Button {
                id: loginButton

                Layout.fillWidth: true
                Layout.preferredHeight: 56

                Layout.topMargin: 7

                enabled:
                    !authManager.loading

                text:
                    authManager.loading
                    ? "Loggar in..."
                    : "Logga in"


                contentItem: Text {
                    text:
                        loginButton.text

                    color:
                        Theme.textOnGreen

                    font.pixelSize: 16
                    font.bold: true

                    horizontalAlignment:
                        Text.AlignHCenter

                    verticalAlignment:
                        Text.AlignVCenter
                }


                background: Rectangle {
                    radius:
                        Theme.radiusMedium

                    color:
                        !loginButton.enabled
                        ? "#7C9B8A"
                        : loginButton.down
                            ? Theme.primaryPressed
                            : Theme.primary
                }


                onClicked: {

                    page.errorMessage = ""


                    if (
                        usernameField.text
                            .trim() === ""
                    ) {

                        page.errorMessage =
                            "Ange användarnamn."

                        return
                    }


                    if (
                        passwordField.text === ""
                    ) {

                        page.errorMessage =
                            "Ange lösenord."

                        return
                    }


                    authManager.login(
                        usernameField.text,
                        passwordField.text
                    )
                }
            }


            Item {
                Layout.fillHeight: true
            }


            // ---------------------------------------------
            // FOOTER
            // ---------------------------------------------

            Text {
                Layout.fillWidth: true

                text:
                    "Kvidinge Golv AB"

                horizontalAlignment:
                    Text.AlignHCenter

                font.pixelSize: 12

                color:
                    Theme.textMuted
            }
        }
    }
}
