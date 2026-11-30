import QtQuick
import QtQuick.Layouts
import HyperX

Item {
    id: root

    property string text: ""
    property bool checked: false

    implicitWidth: row.implicitWidth
    implicitHeight: 20

    RowLayout {
        id: row
        anchors.verticalCenter: parent.verticalCenter
        spacing: 8

        Rectangle {
            id: box
            Layout.preferredWidth: 20
            Layout.preferredHeight: 20
            radius: 4
            color: root.checked ? Theme.checkboxChecked : Theme.pureWhite
            border.width: root.checked ? 0 : 1
            border.color: mouseArea.containsMouse ? Theme.electricCobalt : Theme.checkboxBorder

            Behavior on color {
                ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
            }
            Behavior on border.color {
                ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
            }

            Image {
                anchors.centerIn: parent
                width: 20
                height: 20
                source: Theme.icon("checkmark.svg")
                sourceSize: Qt.size(20, 20)
                fillMode: Image.PreserveAspectFit
                visible: opacity > 0
                opacity: root.checked ? 1.0 : 0.0
                scale: root.checked ? 1.0 : 0.7

                Behavior on opacity {
                    NumberAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
                }
                Behavior on scale {
                    NumberAnimation { duration: Theme.stateDuration; easing.type: Easing.OutBack; easing.overshoot: 0.5 }
                }
            }
        }

        Text {
            text: root.text
            color: Theme.deepInk
            font.family: Theme.fontUi
            font.pixelSize: 14
            font.weight: Font.Normal
            verticalAlignment: Text.AlignVCenter
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.checked = !root.checked
    }
}
