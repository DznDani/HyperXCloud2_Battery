import QtQuick
import QtQuick.Layouts
import HyperX

Rectangle {
    id: root

    property int batteryLevel: 0

    readonly property var cellRanges: ["0–25%", "26–50%", "51–75%", "76–100%"]

    implicitHeight: 114
    radius: 57
    color: "transparent"
    border.width: 1
    border.color: Theme.cobaltBorder

    RowLayout {
        anchors.fill: parent
        anchors.margins: 9
        spacing: 8

        Repeater {
            model: 4

            Rectangle {
                id: cell
                required property int index

                readonly property int minBound: index * 25
                readonly property int maxBound: (index + 1) * 25
                readonly property bool filled: root.batteryLevel > minBound
                readonly property bool isCurrent: root.batteryLevel > minBound && root.batteryLevel <= maxBound

                Layout.fillWidth: true
                Layout.preferredHeight: 96
                radius: 48

                color: filled ? Theme.pureWhite : Theme.cobaltSurface
                border.width: filled ? 0 : 1
                border.color: Theme.cobaltBorder

                Behavior on color {
                    ColorAnimation { duration: Theme.fadeDuration; easing.type: Easing.OutCubic }
                }

                // Active / filled layout: CELL 0X on left, % on right
                RowLayout {
                    anchors.fill: parent
                    anchors.leftMargin: 24
                    anchors.rightMargin: 24
                    visible: cell.filled

                    Text {
                        text: "CELL 0" + (cell.index + 1)
                        color: Theme.deepInk
                        font.family: Theme.fontMono
                        font.pixelSize: 12
                        font.weight: Font.Bold
                        font.letterSpacing: 0.5
                        verticalAlignment: Text.AlignVCenter
                    }

                    Item { Layout.fillWidth: true }

                    Text {
                        text: (cell.isCurrent ? root.batteryLevel : cell.maxBound) + "%"
                        color: Theme.deepInk
                        font.family: Theme.fontMono
                        font.pixelSize: 15
                        font.weight: Font.Bold
                        font.features: ({ "tnum": 1 })
                        verticalAlignment: Text.AlignVCenter
                    }
                }

                // Unfilled layout: centered range label
                Text {
                    anchors.centerIn: parent
                    visible: !cell.filled
                    text: root.cellRanges[cell.index]
                    color: Theme.cobaltMutedText
                    font.family: Theme.fontMono
                    font.pixelSize: 12
                    font.weight: Font.Bold
                    font.letterSpacing: 0.5
                }
            }
        }
    }
}
