import QtQuick
import QtQuick.Layouts
import HyperX

Item {
    id: root

    signal saved()

    property string draftColorHigh: "#0000FF"
    property string draftColorHighText: "#FFFFFF"
    property string draftColorMed: "#800080"
    property string draftColorMedText: "#FFFFFF"
    property string draftColorLow: "#CC0000"
    property string draftColorLowText: "#FFFFFF"
    property int draftRefreshMinutes: 5
    property bool draftBatteryIcon: false
    property bool draftAutostart: false
    property bool draftLowPopupEnabled: false
    property int draftLowPopupLevel: 20

    function syncFromBackend() {
        draftColorHigh = backend.colorHigh
        draftColorHighText = backend.colorHighText
        draftColorMed = backend.colorMed
        draftColorMedText = backend.colorMedText
        draftColorLow = backend.colorLow
        draftColorLowText = backend.colorLowText
        draftRefreshMinutes = backend.refreshMinutes
        draftBatteryIcon = backend.batteryIcon
        draftAutostart = backend.autostart
        draftLowPopupEnabled = backend.lowBatteryPopupEnabled
        draftLowPopupLevel = backend.lowBatteryPopupLevel
    }

    function resetToDefaults() {
        const defs = backend.defaultSettings()
        draftColorHigh = defs.colorHigh
        draftColorHighText = defs.colorHighText
        draftColorMed = defs.colorMed
        draftColorMedText = defs.colorMedText
        draftColorLow = defs.colorLow
        draftColorLowText = defs.colorLowText
        draftRefreshMinutes = defs.refreshMinutes
        draftBatteryIcon = defs.batteryIcon
        draftAutostart = defs.autostart
        draftLowPopupEnabled = defs.lowBatteryPopupEnabled
        draftLowPopupLevel = defs.lowBatteryPopupLevel
    }

    Component.onCompleted: syncFromBackend()

    Connections {
        target: backend
        function onSettingsChanged() {
            root.syncFromBackend()
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 32
        spacing: 14

        // Header Row
        RowLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 82
            spacing: 16

            ColumnLayout {
                Layout.fillWidth: true
                Layout.alignment: Qt.AlignTop
                spacing: 8

                Rectangle {
                    implicitWidth: cfgEyebrow.implicitWidth + 18
                    implicitHeight: 26
                    radius: 4
                    color: "transparent"
                    border.width: 1
                    border.color: Theme.cobaltBorder

                    Text {
                        id: cfgEyebrow
                        anchors.centerIn: parent
                        text: "HYPERX CLOUD II BATTERY MONITOR / CONFIGURATION"
                        color: Theme.pureWhite
                        font.family: Theme.fontMono
                        font.pixelSize: 12
                        font.weight: Font.Bold
                        font.letterSpacing: 0.5
                    }
                }

                Text {
                    text: "Settings"
                    color: Theme.pureWhite
                    font.family: Theme.fontDisplay
                    font.pixelSize: 44
                    font.weight: Font.Bold
                    font.letterSpacing: -1.0
                    Layout.preferredHeight: 48
                    verticalAlignment: Text.AlignVCenter
                }
            }

            RowLayout {
                Layout.alignment: Qt.AlignTop | Qt.AlignRight
                spacing: 8

                CobaltPillButton {
                    text: "Reset Defaults"
                    variant: "secondary"
                    iconSource: Theme.icon("reset.svg")
                    iconSize: 15
                    onClicked: root.resetToDefaults()
                }

                CobaltPillButton {
                    text: "Save"
                    variant: "primary"
                    onClicked: {
                        backend.saveSettings(
                            root.draftColorHigh,
                            root.draftColorHighText,
                            root.draftColorMed,
                            root.draftColorMedText,
                            root.draftColorLow,
                            root.draftColorLowText,
                            root.draftRefreshMinutes,
                            root.draftBatteryIcon,
                            root.draftAutostart,
                            root.draftLowPopupEnabled,
                            root.draftLowPopupLevel
                        )
                        root.saved()
                    }
                }
            }
        }

        // Two-Column Settings Cards
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 16

            // Left Card: Battery Level Thresholds (7 cols ~518px)
            Rectangle {
                Layout.preferredWidth: 518
                Layout.fillHeight: true
                radius: 16
                color: Theme.pureWhite

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 24
                    spacing: 12

                    // Card Header with dynamic Background/Text vs Fill/Outline labels
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        RowLayout {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 16
                            spacing: 8

                            Item { Layout.preferredWidth: 231 }

                            Text {
                                Layout.fillWidth: true
                                text: root.draftBatteryIcon ? "FILL" : "BACKGROUND"
                                color: Theme.mutedInk
                                font.family: Theme.fontMono
                                font.pixelSize: 10
                                font.weight: Font.Bold
                                font.letterSpacing: 0.5
                            }

                            Text {
                                Layout.fillWidth: true
                                text: root.draftBatteryIcon ? "OUTLINE" : "TEXT"
                                color: Theme.mutedInk
                                font.family: Theme.fontMono
                                font.pixelSize: 10
                                font.weight: Font.Bold
                                font.letterSpacing: 0.5
                            }
                        }

                        Text {
                            text: "Battery Level Thresholds"
                            color: Theme.deepInk
                            font.family: Theme.fontDisplay
                            font.pixelSize: 24
                            font.weight: Font.Bold
                            font.letterSpacing: -0.25
                            Layout.preferredHeight: 30
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    // Three threshold rows
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 16

                        // Row 1: High (50-100)
                        RowLayout {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 42
                            spacing: 8

                            Text {
                                Layout.preferredWidth: 231
                                text: "Battery level high (50-100):"
                                color: Theme.deepInk
                                font.family: Theme.fontUi
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorHigh
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorHigh)
                                    if (picked.length > 0) root.draftColorHigh = picked
                                }
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorHighText
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorHighText)
                                    if (picked.length > 0) root.draftColorHighText = picked
                                }
                            }
                        }

                        // Row 2: Medium (20-49)
                        RowLayout {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 42
                            spacing: 8

                            Text {
                                Layout.preferredWidth: 231
                                text: "Battery level medium (20-49):"
                                color: Theme.deepInk
                                font.family: Theme.fontUi
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorMed
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorMed)
                                    if (picked.length > 0) root.draftColorMed = picked
                                }
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorMedText
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorMedText)
                                    if (picked.length > 0) root.draftColorMedText = picked
                                }
                            }
                        }

                        // Row 3: Low (0-19)
                        RowLayout {
                            Layout.fillWidth: true
                            Layout.preferredHeight: 42
                            spacing: 8

                            Text {
                                Layout.preferredWidth: 231
                                text: "Battery level low (0-19):"
                                color: Theme.deepInk
                                font.family: Theme.fontUi
                                font.pixelSize: 15
                                font.weight: Font.DemiBold
                                elide: Text.ElideRight
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorLow
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorLow)
                                    if (picked.length > 0) root.draftColorLow = picked
                                }
                            }

                            CobaltColorSwatch {
                                Layout.fillWidth: true
                                hexValue: root.draftColorLowText
                                onClicked: {
                                    const picked = backend.pickColor(root.draftColorLowText)
                                    if (picked.length > 0) root.draftColorLowText = picked
                                }
                            }
                        }
                    }

                    Item { Layout.fillHeight: true }
                }
            }

            // Right Card: System Options (5 cols ~365px)
            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                radius: 16
                color: Theme.pureWhite

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 24
                    spacing: 14

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Text {
                            text: "BEHAVIOR & POLLING"
                            color: Theme.mutedInk
                            font.family: Theme.fontMono
                            font.pixelSize: 12
                            font.weight: Font.Bold
                            font.letterSpacing: 0.5
                            Layout.preferredHeight: 16
                            verticalAlignment: Text.AlignVCenter
                        }

                        Text {
                            text: "System Options"
                            color: Theme.deepInk
                            font.family: Theme.fontDisplay
                            font.pixelSize: 24
                            font.weight: Font.Bold
                            font.letterSpacing: -0.25
                            Layout.preferredHeight: 30
                            verticalAlignment: Text.AlignVCenter
                        }
                    }

                    // Refresh interval input
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 4

                        Text {
                            text: "Refresh icon every X minutes:"
                            color: Theme.deepInk
                            font.family: Theme.fontUi
                            font.pixelSize: 13
                            font.weight: Font.DemiBold
                            font.letterSpacing: 0.25
                            Layout.preferredHeight: 18
                            verticalAlignment: Text.AlignVCenter
                        }

                        CobaltNumberField {
                            Layout.fillWidth: true
                            value: root.draftRefreshMinutes
                            minValue: 1
                            maxValue: 999
                            onValueEdited: function(v) { root.draftRefreshMinutes = v }
                        }
                    }

                    // System checkboxes + Low battery popup row
                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 8

                        CobaltCheckBox {
                            text: "Use battery as icon."
                            checked: root.draftBatteryIcon
                            onCheckedChanged: root.draftBatteryIcon = checked
                        }

                        CobaltCheckBox {
                            text: "Start program at startup."
                            checked: root.draftAutostart
                            onCheckedChanged: root.draftAutostart = checked
                        }

                        RowLayout {
                            Layout.fillWidth: true
                            spacing: 8

                            CobaltCheckBox {
                                text: "Low battery popup"
                                checked: root.draftLowPopupEnabled
                                onCheckedChanged: root.draftLowPopupEnabled = checked
                            }

                            Item { Layout.fillWidth: true }

                            CobaltNumberField {
                                compact: true
                                enabled: root.draftLowPopupEnabled
                                value: root.draftLowPopupLevel
                                minValue: 1
                                maxValue: 99
                                suffix: "%"
                                onValueEdited: function(v) { root.draftLowPopupLevel = v }
                            }
                        }
                    }

                    Item { Layout.fillHeight: true }
                }
            }
        }
    }
}
