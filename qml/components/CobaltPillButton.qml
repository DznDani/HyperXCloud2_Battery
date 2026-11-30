import QtQuick
import QtQuick.Layouts
import HyperX

Rectangle {
    id: root

    property string text: ""
    property url iconSource: ""
    property int iconSize: 15
    property string variant: "secondary" // "secondary" | "primary"
    property bool spinIcon: false

    signal clicked()

    readonly property bool isPrimary: variant === "primary"

    implicitWidth: contentRow.implicitWidth + (isPrimary ? 48 : 34)
    implicitHeight: isPrimary ? 34 : 36
    radius: height / 2

    color: {
        if (isPrimary) {
            return mouseArea.pressed ? Theme.fieldBorder
                 : (mouseArea.containsMouse ? Theme.pureWhiteHover : Theme.pureWhite)
        }
        return mouseArea.pressed ? Theme.cobaltBorder
             : (mouseArea.containsMouse ? Theme.cobaltHover : Theme.cobaltSurface)
    }
    border.width: isPrimary ? 0 : 1
    border.color: Theme.cobaltBorder

    Behavior on color {
        ColorAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
    }

    scale: mouseArea.pressed ? 0.97 : 1.0
    Behavior on scale {
        NumberAnimation { duration: Theme.stateDuration; easing.type: Easing.OutCubic }
    }

    RowLayout {
        id: contentRow
        anchors.centerIn: parent
        spacing: 8

        Image {
            id: iconImg
            visible: root.iconSource.toString().length > 0
            source: root.iconSource
            sourceSize: Qt.size(root.iconSize, root.iconSize)
            Layout.preferredWidth: root.iconSize
            Layout.preferredHeight: root.iconSize
            fillMode: Image.PreserveAspectFit

            RotationAnimator on rotation {
                from: 0
                to: 360
                duration: 750
                loops: Animation.Infinite
                running: root.spinIcon && iconImg.visible
                onStopped: iconImg.rotation = 0
            }
        }

        Text {
            text: root.text
            color: root.isPrimary ? Theme.deepInk : Theme.pureWhite
            font.family: Theme.fontUi
            font.pixelSize: 13
            font.weight: Font.DemiBold
            font.letterSpacing: 0.25
            verticalAlignment: Text.AlignVCenter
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
