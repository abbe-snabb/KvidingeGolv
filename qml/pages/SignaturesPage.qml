import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts


Item {
    id: page

    signal backRequested()

    property var workOrder: null

    property string localError: ""


    Connections {
        target: signatureService

        function onSignatureCreated() {
            signatureCanvas.clearPad()
        }
    }


    Rectangle {
        anchors.fill: parent
        color: "#F6F8F5"
    }


    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 20

        spacing: 14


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


                Text {
                    text:
                        "Kundsignering"

                    font.pixelSize: 24
                    font.bold: true

                    color: "#15241C"
                }


                Text {
                    Layout.fillWidth: true

                    text:
                        page.workOrder
                        ? page.workOrder.projectName
                        : ""

                    font.pixelSize: 12

                    color: "#68786E"

                    elide:
                        Text.ElideRight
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


                Rectangle {
                    Layout.fillWidth: true

                    implicitHeight:
                        signingColumn.implicitHeight
                        + 32

                    radius: 12

                    color: "#FFFFFF"

                    border.width: 1
                    border.color: "#DCE7DF"


                    ColumnLayout {
                        id: signingColumn

                        anchors.left:
                            parent.left

                        anchors.right:
                            parent.right

                        anchors.top:
                            parent.top

                        anchors.margins: 16

                        spacing: 10


                        Text {
                            text:
                                "Ny kundsignering"

                            font.pixelSize: 17
                            font.bold: true
                        }


                        TextField {
                            id: customerNameField

                            Layout.fillWidth: true

                            placeholderText:
                                "Kundens namn"

                            text:
                                page.workOrder
                                ? page.workOrder.customerName
                                : ""
                        }


                        Text {
                            text:
                                "Signera i rutan"

                            font.pixelSize: 13

                            color: "#68786E"
                        }


                        Rectangle {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 220

                            radius: 8

                            color: "#FFFFFF"

                            border.width: 1
                            border.color: "#B8C0BB"


                            Canvas {
                                id: signatureCanvas

                                anchors.fill: parent
                                anchors.margins: 4

                                renderTarget:
                                    Canvas.Image

                                property bool hasInk: false


                                function clearPad() {
                                    const ctx =
                                        getContext("2d")

                                    ctx.clearRect(
                                        0,
                                        0,
                                        width,
                                        height
                                    )

                                    hasInk = false

                                    requestPaint()
                                }


                                MouseArea {
                                    anchors.fill: parent


                                    onPressed: {
                                        const ctx =
                                            signatureCanvas
                                                .getContext(
                                                    "2d"
                                                )

                                        ctx.strokeStyle =
                                            "#111111"

                                        ctx.lineWidth = 2.5

                                        ctx.lineCap =
                                            "round"

                                        ctx.lineJoin =
                                            "round"

                                        ctx.beginPath()

                                        ctx.moveTo(
                                            mouse.x,
                                            mouse.y
                                        )
                                    }


                                    onPositionChanged: {
                                        if (!pressed)
                                            return


                                        const ctx =
                                            signatureCanvas
                                                .getContext(
                                                    "2d"
                                                )

                                        ctx.lineTo(
                                            mouse.x,
                                            mouse.y
                                        )

                                        ctx.stroke()

                                        signatureCanvas
                                            .hasInk =
                                            true
                                    }


                                    onReleased: {
                                        const ctx =
                                            signatureCanvas
                                                .getContext(
                                                    "2d"
                                                )

                                        ctx.closePath()
                                    }
                                }
                            }
                        }


                        Button {
                            text:
                                "Rensa signatur"

                            onClicked: {
                                signatureCanvas
                                    .clearPad()
                            }
                        }


                        Text {
                            Layout.fillWidth: true

                            visible:
                                page.localError !== "" ||
                                signatureService
                                    .saveErrorMessage !== ""

                            text:
                                page.localError !== ""
                                ? page.localError
                                : signatureService
                                      .saveErrorMessage

                            color: "#B3261E"

                            wrapMode:
                                Text.WordWrap
                        }


                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 52

                            enabled:
                                !signatureService.saving

                            text:
                                signatureService.saving
                                ? "Sparar..."
                                : "Spara signering"


                            onClicked: {
                                page.localError = ""


                                if (
                                    customerNameField
                                        .text
                                        .trim()
                                    === ""
                                ) {
                                    page.localError =
                                        "Kundens namn måste anges."

                                    return
                                }


                                if (
                                    !signatureCanvas
                                        .hasInk
                                ) {
                                    page.localError =
                                        "Kunden måste signera först."

                                    return
                                }


                                const png =
                                    signatureCanvas
                                        .toDataURL(
                                            "image/png"
                                        )


                                signatureService
                                    .createSignature(
                                        page.workOrder.id,
                                        customerNameField.text,
                                        png
                                    )
                            }
                        }
                    }
                }


                Text {
                    text:
                        "Tidigare signeringar"

                    font.pixelSize: 19
                    font.bold: true

                    color: "#15241C"
                }


                BusyIndicator {
                    visible:
                        signatureService.loading

                    running:
                        signatureService.loading

                    Layout.alignment:
                        Qt.AlignHCenter
                }


                Text {
                    visible:
                        !signatureService.loading &&
                        signatureService
                            .signatures.length === 0

                    text:
                        "Ingen kundsignering registrerad."

                    color: "#68786E"
                }


                Repeater {
                    model:
                        signatureService
                            .signatures


                    delegate: Rectangle {
                        required property var modelData

                        Layout.fillWidth: true

                        implicitHeight:
                            historyColumn.implicitHeight
                            + 32

                        radius: 12

                        color: "#FFFFFF"

                        border.width: 1
                        border.color: "#DCE7DF"


                        ColumnLayout {
                            id: historyColumn

                            anchors.left:
                                parent.left

                            anchors.right:
                                parent.right

                            anchors.top:
                                parent.top

                            anchors.margins: 16

                            spacing: 8


                            Text {
                                text:
                                    modelData.customerName

                                font.pixelSize: 16
                                font.bold: true
                            }


                            Text {
                                text:
                                    modelData.signedAt

                                font.pixelSize: 12

                                color: "#68786E"
                            }


                            Image {
                                visible:
                                    modelData.localUrl
                                    !== ""

                                Layout.fillWidth: true
                                Layout.preferredHeight: 130

                                source:
                                    modelData.localUrl

                                fillMode:
                                    Image.PreserveAspectFit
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
        if (page.workOrder) {
            signatureService.loadSignatures(
                page.workOrder.id
            )
        }
    }
}
