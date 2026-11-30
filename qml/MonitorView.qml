import QtQuick
import QtQuick.Layouts
import HyperX

Item {
    id: root

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        // Top Header & Battery Readout
        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 114
            spacing: 16

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                spacing: 8

                // Eyebrow tag
                Rectangle {
                    implicitWidth: eyebrowText.implicitWidth + 18
                    implicitHeight: 26
                    radius: 4
                    color: "transparent"
                    border.width: 1
                    border.color: Theme.cobaltBorder

                    Text {
                        id: eyebrowText
                        anchors.centerIn: parent
                        text: "HYPERX CLOUD II BATTERY MONITOR"
                        color: Theme.pureWhite
                        font.family: Theme.fontMono
                        font.pixelSize: 12
                        font.weight: Font.Bold
                        font.letterSpacing: 0.5
                    }
                }

                // H1 Status
                Text {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 48
                    text: backend.statusText
                    color: Theme.pureWhite
                    font.family: Theme.fontDisplay
                    font.pixelSize: 44
                    font.weight: Font.Bold
                    font.letterSpacing: -1.0
                    fontSizeMode: Text.HorizontalFit
                    minimumPixelSize: 24
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                }

                // Subtitle (Manufacturer · Model)
                Text {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 24
                    text: backend.deviceSubtitle
                    color: Theme.cobaltMutedText
                    font.family: Theme.fontUi
                    font.pixelSize: 18
                    font.weight: Font.DemiBold
                    verticalAlignment: Text.AlignVCenter
                    elide: Text.ElideRight
                }
            }

            // Right actions & circular battery readout
            RowLayout {
                Layout.alignment: Qt.AlignVCenter | Qt.AlignRight
                spacing: 16

                CobaltPillButton {
                    text: "Refresh Now"
                    variant: "secondary"
                    iconSource: Theme.icon("refresh.svg")
                    iconSize: 15
                    spinIcon: backend.polling
                    onClicked: backend.refreshNow()
                }

                Rectangle {
                    Layout.preferredWidth: 112
                    Layout.preferredHeight: 112
                    radius: 56
                    color: Theme.pureWhite

                    Text {
                        anchors.centerIn: parent
                        text: backend.batteryLevel > 0 ? (backend.batteryLevel + "%") : "--"
                        color: Theme.deepInk
                        font.family: Theme.fontDisplay
                        font.pixelSize: 36
                        font.weight: Font.Bold
                        font.letterSpacing: -0.75
                        font.features: ({ "tnum": 1 })
                    }
                }
            }
        }

        // 4-cell segmented battery bar
        BatterySegmentsBar {
            Layout.fillWidth: true
            batteryLevel: backend.batteryLevel
        }
    }
}
