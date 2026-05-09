import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.3
import QtMultimedia 6.5
import qt_rpi_camera_monitor 1.0

ApplicationWindow {
    id: appWindow
    visible: true
    width: 1280
    height: 720
    title: qsTr("Camera Monitor")
    color: "#FFFFFF" // Light mode background

    // Accent color per project UI guidelines
    property color accentColor: "#00A3FF"

    // The C++ camera object exposed to QML (registered in main.cpp)
    RtspCamera {
        id: camera
    }

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            spacing: 8

            Label {
                text: qsTr("Camera Monitor")
                font.bold: true
                Layout.alignment: Qt.AlignVCenter
            }

            Item { Layout.fillWidth: true }

            TextField {
                id: urlField
                placeholderText: "rtsp://IP:PORT/stream"
                text: ""
                Layout.preferredWidth: 520
            }

            Button {
                id: connectButton
                text: qsTr("Connect")
                onClicked: {
                    camera.streamUrl = urlField.text
                    camera.start()
                }
                background: Rectangle { color: accentColor; radius: 6 }
                contentItem: Text { text: connectButton.text; color: "white"; anchors.centerIn: parent; font.bold: true }
            }

            Button {
                id: stopButton
                text: qsTr("Stop")
                onClicked: camera.stop()
                background: Rectangle { color: "#E0E0E0"; radius: 6 }
            }
        }
    }

    ColumnLayout {
        anchors {
            top: parent.top
            topMargin: header.height + 12
            left: parent.left
            right: parent.right
            bottom: parent.bottom
            leftMargin: 12
            rightMargin: 12
            bottomMargin: 12
        }
        spacing: 12

        Rectangle {
            id: videoArea
            Layout.fillWidth: true
            Layout.fillHeight: true
            color: "#000000"
            radius: 8
            border.color: "#E0E0E0"

            VideoOutput {
                id: cameraOutput
                anchors.fill: parent
                fillMode: VideoOutput.PreserveAspectFit
                Component.onCompleted: camera.videoOutput = cameraOutput
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 12

            Label {
                id: statusLabel
                text: {
                    switch (camera.status) {
                    case RtspCamera.Disconnected: return qsTr("Disconnected")
                    case RtspCamera.Connecting: return qsTr("Connecting...")
                    case RtspCamera.Live: return qsTr("Live")
                    case RtspCamera.Error: return qsTr("Error: ") + camera.errorMessage
                    default: return ""
                    }
                }
                color: camera.status === RtspCamera.Live ? accentColor : "#333333"
            }

            Item { Layout.fillWidth: true }

            Text {
                text: camera.errorMessage
                color: "#FF4B4B"
                visible: camera.errorMessage.length > 0
            }
        }
    }
}
