import QtQuick
import QtQuick.Controls.Basic
import QtQuick.Layouts
import QtQuick.Dialogs


Item {
    id: page

    signal backRequested()

    property int workOrderId: 0
    property string workOrderName: ""

    property url selectedPhoto: ""


    Connections {
        target: photoService

        function onPhotoUploaded() {
            page.selectedPhoto = ""

            commentField.text = ""

            categoryCombo.currentIndex = 0
        }
    }


    FileDialog {
        id: photoDialog

        title:
            "Välj bild"

        fileMode:
            FileDialog.OpenFile

        nameFilters: [
            "Bilder (*.jpg *.jpeg *.png *.webp)"
        ]


        onAccepted: {
            page.selectedPhoto =
                selectedFile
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
                    text: "Bilder"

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
                        uploadColumn.implicitHeight
                        + 32

                    radius: 12

                    color: "#FFFFFF"

                    border.width: 1
                    border.color: "#DCE7DF"


                    ColumnLayout {
                        id: uploadColumn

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
                                "Lägg till foto"

                            font.pixelSize: 17
                            font.bold: true
                        }


                        ComboBox {
                            id: categoryCombo

                            Layout.fillWidth: true

                            model: [
                                "Före",
                                "Under arbete",
                                "Efter",
                                "Övrigt"
                            ]
                        }


                        TextField {
                            id: commentField

                            Layout.fillWidth: true

                            placeholderText:
                                "Kommentar"
                        }


                        Image {
                            visible:
                                page.selectedPhoto
                                !== ""

                            Layout.fillWidth: true

                            Layout.preferredHeight:
                                180

                            source:
                                page.selectedPhoto

                            fillMode:
                                Image.PreserveAspectFit
                        }


                        Button {
                            Layout.fillWidth: true

                            text:
                                page.selectedPhoto === ""
                                ? "Välj bild"
                                : "Byt bild"

                            onClicked: {
                                photoDialog.open()
                            }
                        }


                        Text {
                            Layout.fillWidth: true

                            visible:
                                photoService
                                    .uploadErrorMessage
                                !== ""

                            text:
                                photoService
                                    .uploadErrorMessage

                            color: "#B3261E"

                            wrapMode:
                                Text.WordWrap
                        }


                        Button {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 50

                            enabled:
                                page.selectedPhoto
                                    !== "" &&
                                !photoService.uploading

                            text:
                                photoService.uploading
                                ? "Laddar upp..."
                                : "Ladda upp foto"


                            onClicked: {
                                photoService.uploadPhoto(
                                    page.workOrderId,
                                    page.selectedPhoto.toString(),
                                    commentField.text,
                                    categoryCombo.currentText
                                )
                            }
                        }
                    }
                }


                Text {
                    text: "Fotodokumentation"

                    font.pixelSize: 19
                    font.bold: true

                    color: "#15241C"
                }


                BusyIndicator {
                    visible:
                        photoService.loading

                    running:
                        photoService.loading

                    Layout.alignment:
                        Qt.AlignHCenter
                }


                Text {
                    visible:
                        !photoService.loading &&
                        photoService.photos.length
                            === 0

                    text:
                        "Inga bilder uppladdade."

                    color: "#68786E"
                }


                Repeater {
                    model:
                        photoService.photos


                    delegate: Rectangle {
                        required property var modelData

                        Layout.fillWidth: true

                        implicitHeight:
                            photoColumn.implicitHeight
                            + 32

                        radius: 12

                        color: "#FFFFFF"

                        border.width: 1
                        border.color: "#DCE7DF"


                        ColumnLayout {
                            id: photoColumn

                            anchors.left:
                                parent.left

                            anchors.right:
                                parent.right

                            anchors.top:
                                parent.top

                            anchors.margins: 16

                            spacing: 8


                            RowLayout {
                                Layout.fillWidth: true


                                Text {
                                    Layout.fillWidth: true

                                    text:
                                        modelData.category

                                    font.bold: true
                                }


                                Text {
                                    text:
                                        modelData.date

                                    color: "#68786E"

                                    font.pixelSize: 12
                                }
                            }


                            Image {
                                visible:
                                    modelData.localUrl
                                    !== ""

                                Layout.fillWidth: true

                                Layout.preferredHeight:
                                    220

                                source:
                                    modelData.localUrl

                                fillMode:
                                    Image.PreserveAspectFit

                                asynchronous: true
                            }


                            Text {
                                visible:
                                    modelData.comment
                                    !== ""

                                Layout.fillWidth: true

                                text:
                                    modelData.comment

                                wrapMode:
                                    Text.WordWrap

                                color: "#53665A"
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
        photoService.loadPhotos(
            page.workOrderId
        )
    }
}
