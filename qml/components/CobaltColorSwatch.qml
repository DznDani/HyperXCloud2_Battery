import QtQuick
import QtQuick.Layouts
import HyperX

Rectangle {
    id: root

    property string hexValue: "#0000FF"
    signal clicked()

    implicitWidth: 112
    implicitHeight: 42
    radius: 8
    color: mouseArea.containsMouse ? Theme.pureWhite : Theme.fieldFill
    border.width: 1
    border.color: mouseArea.containsMouse ? Theme.electricCobalt : Theme.fieldBorder

    Behavior on color {
        ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
    }
    Behavior on border.color {
        ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
    }

    RowLayout {
        anchors.fill: parent
        anchors.margins: 5
        spacing: 8

        Rectangle {
            Layout.preferredWidth: 32
            Layout.preferredHeight: 32
            radius: 4
            color: root.hexValue
            border.width: 1
            border.color: Theme.fieldBorder

            Behavior on color {
                ColorAnimation { duration: Theme.stateDuration }
            }
        }

        Text {
            Layout.fillWidth: true
            text: root.hexValue.toUpperCase()
            color: Theme.deepInk
            font.family: Theme.fontMono
            font.pixelSize: 12
            font.weight: Font.Bold
            font.letterSpacing: 0.5
            font.features: ({ "tnum": 1 })
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }
    }

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
