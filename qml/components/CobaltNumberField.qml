import QtQuick
import QtQuick.Layouts
import HyperX

Rectangle {
    id: root

    property int value: 5
    property int minValue: 1
    property int maxValue: 999
    property string suffix: ""
    property bool compact: false

    signal valueEdited(int newValue)

    function commitValue(v) {
        const clamped = Math.max(minValue, Math.min(maxValue, v))
        if (value !== clamped) {
            value = clamped
            valueEdited(clamped)
        }
        input.text = String(clamped)
    }

    onValueChanged: {
        if (!input.activeFocus) {
            input.text = String(value)
        }
    }

    implicitWidth: compact ? 74 : 200
    implicitHeight: compact ? 24 : 38
    radius: compact ? 6 : 8
    color: Theme.fieldFill
    border.width: 1
    border.color: input.activeFocus ? Theme.electricCobalt : Theme.fieldBorder
    opacity: enabled ? 1.0 : 0.5

    Behavior on border.color {
        ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
    }

    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: root.compact ? 8 : 17
        anchors.rightMargin: root.compact ? 4 : 8
        spacing: 4

        TextInput {
            id: input
            Layout.fillWidth: true
            text: String(root.value)
            color: Theme.deepInk
            selectionColor: Theme.electricCobalt
            selectedTextColor: Theme.pureWhite
            font.family: Theme.fontMono
            font.pixelSize: root.compact ? 12 : 14
            font.weight: Font.Normal
            font.features: ({ "tnum": 1 })
            verticalAlignment: TextInput.AlignVCenter
            validator: IntValidator { bottom: root.minValue; top: root.maxValue }
            selectByMouse: true

            onEditingFinished: {
                const parsed = parseInt(text, 10)
                root.commitValue(isNaN(parsed) ? root.value : parsed)
            }
        }

        Text {
            visible: root.suffix.length > 0
            text: root.suffix
            color: Theme.mutedInk
            font.family: Theme.fontMono
            font.pixelSize: 11
            font.weight: Font.Bold
            verticalAlignment: Text.AlignVCenter
        }

        Row {
            spacing: 2

            Rectangle {
                width: root.compact ? 14 : 20
                height: root.compact ? 16 : 22
                radius: 4
                color: decMouse.containsMouse ? Theme.fieldBorder : "transparent"
                Text {
                    anchors.centerIn: parent
                    text: "−"
                    color: Theme.mutedInk
                    font.family: Theme.fontMono
                    font.pixelSize: root.compact ? 11 : 13
                    font.weight: Font.Bold
                }
                MouseArea {
                    id: decMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.commitValue(root.value - 1)
                }
            }

            Rectangle {
                width: root.compact ? 14 : 20
                height: root.compact ? 16 : 22
                radius: 4
                color: incMouse.containsMouse ? Theme.fieldBorder : "transparent"
                Text {
                    anchors.centerIn: parent
                    text: "+"
                    color: Theme.mutedInk
                    font.family: Theme.fontMono
                    font.pixelSize: root.compact ? 11 : 13
                    font.weight: Font.Bold
                }
                MouseArea {
                    id: incMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: root.commitValue(root.value + 1)
                }
            }
        }
    }

    WheelHandler {
        onWheel: function(event) {
            if (!root.enabled) return
            const delta = event.angleDelta.y > 0 ? 1 : -1
            root.commitValue(root.value + delta)
            event.accepted = true
        }
    }
}
