import QtQuick
import QtQuick.Layouts
import HyperX

Window {
    id: root

    property bool animReady: false

    title: "HyperX Cloud II Battery Monitor"
    visible: false
    color: Theme.electricCobalt
    flags: Qt.Window | Qt.WindowTitleHint | Qt.WindowSystemMenuHint | Qt.WindowMinimizeButtonHint | Qt.WindowCloseButtonHint

    // Slight headroom around 913..1043 x 292..462 so OutBack bounce isn't clamped by OS constraints
    minimumWidth: 890
    maximumWidth: 1068
    minimumHeight: 270
    maximumHeight: 486

    width: backend.activeTab === 0 ? 913 : 1043
    height: backend.activeTab === 0 ? 292 : 462

    Behavior on width {
        enabled: root.animReady
        NumberAnimation {
            duration: Theme.bounceDuration
            easing.type: Easing.OutBack
            easing.overshoot: Theme.bounceOvershoot
        }
    }

    Behavior on height {
        enabled: root.animReady
        NumberAnimation {
            duration: Theme.bounceDuration
            easing.type: Easing.OutBack
            easing.overshoot: Theme.bounceOvershoot
        }
    }

    Component.onCompleted: {
        Theme.fontDisplay = backend.fontDisplay
        Theme.fontUi = backend.fontUi
        Theme.fontMono = backend.fontMono
        animReady = true
    }

    RowLayout {
        anchors.fill: parent
        spacing: 0

        // Left Navigation Rail (fixed 80px)
        Item {
            id: leftRail
            Layout.preferredWidth: 80
            Layout.fillHeight: true

            // 1px hairline right divider
            Rectangle {
                anchors.top: parent.top
                anchors.bottom: parent.bottom
                anchors.right: parent.right
                width: 1
                color: Theme.cobaltBorder
            }

            // Primary Navigation Stack (Monitor / Settings)
            Item {
                id: navPrimary
                anchors.top: parent.top
                anchors.topMargin: 24
                anchors.horizontalCenter: parent.horizontalCenter
                width: 44
                height: 104

                // Inactive slot backgrounds (Monitor at y=0, Settings at y=60)
                Rectangle {
                    y: 0
                    width: 44
                    height: 44
                    radius: 12
                    color: monitorMouse.containsMouse && backend.activeTab !== 0 ? Theme.cobaltHover : Theme.cobaltSurface
                    border.width: 1
                    border.color: Theme.cobaltBorder
                    Behavior on color { ColorAnimation { duration: Theme.stateDuration } }
                }

                Rectangle {
                    y: 60
                    width: 44
                    height: 44
                    radius: 12
                    color: settingsMouse.containsMouse && backend.activeTab !== 1 ? Theme.cobaltHover : Theme.cobaltSurface
                    border.width: 1
                    border.color: Theme.cobaltBorder
                    Behavior on color { ColorAnimation { duration: Theme.stateDuration } }
                }

                // Sliding active white pill with minimal bounce
                Rectangle {
                    id: activePill
                    x: 0
                    y: backend.activeTab === 0 ? 0 : 60
                    width: 44
                    height: 44
                    radius: 12
                    color: Theme.pureWhite

                    Behavior on y {
                        enabled: root.animReady
                        NumberAnimation {
                            duration: 220
                            easing.type: Easing.OutBack
                            easing.overshoot: Theme.bounceOvershoot
                        }
                    }
                }

                // Monitor button icon + click target
                Item {
                    y: 0
                    width: 44
                    height: 44

                    Image {
                        anchors.centerIn: parent
                        width: backend.activeTab === 0 ? 18 : 16
                        height: backend.activeTab === 0 ? 18 : 14
                        source: backend.activeTab === 0
                                ? Theme.icon("nav-monitor-active.svg")
                                : Theme.icon("nav-monitor-inactive.svg")
                        sourceSize: Qt.size(width, height)
                        fillMode: Image.PreserveAspectFit
                    }

                    MouseArea {
                        id: monitorMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: backend.activeTab = 0
                    }
                }

                // Settings button icon + click target
                Item {
                    y: 60
                    width: 44
                    height: 44

                    Image {
                        anchors.centerIn: parent
                        width: backend.activeTab === 1 ? 14 : 18
                        height: backend.activeTab === 1 ? 14 : 18
                        source: backend.activeTab === 1
                                ? Theme.icon("nav-settings-active.svg")
                                : Theme.icon("nav-settings-inactive.svg")
                        sourceSize: Qt.size(width, height)
                        fillMode: Image.PreserveAspectFit
                    }

                    MouseArea {
                        id: settingsMouse
                        anchors.fill: parent
                        hoverEnabled: true
                        cursorShape: Qt.PointingHandCursor
                        onClicked: backend.activeTab = 1
                    }
                }
            }

            // Bottom About Button
            Rectangle {
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 24
                anchors.horizontalCenter: parent.horizontalCenter
                width: 44
                height: 44
                radius: 12
                color: aboutMouse.pressed ? Theme.cobaltBorder
                     : (aboutMouse.containsMouse ? Theme.cobaltHover : Theme.cobaltSurface)
                border.width: 1
                border.color: Theme.cobaltBorder

                Behavior on color { ColorAnimation { duration: Theme.stateDuration } }

                Image {
                    anchors.centerIn: parent
                    width: 18
                    height: 18
                    source: Theme.icon("nav-about.svg")
                    sourceSize: Qt.size(18, 18)
                    fillMode: Image.PreserveAspectFit
                }

                MouseArea {
                    id: aboutMouse
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: backend.openAboutUrl()
                }
            }
        }

        // Main Animated Workspace
        Item {
            id: workspace
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true

            MonitorView {
                id: monitorView
                width: workspace.width
                height: 292
                x: 0
                y: backend.activeTab === 0 ? 0 : -16
                opacity: backend.activeTab === 0 ? 1.0 : 0.0
                visible: opacity > 0.01
                enabled: backend.activeTab === 0

                Behavior on y {
                    enabled: root.animReady
                    NumberAnimation {
                        duration: Theme.bounceDuration
                        easing.type: Easing.OutBack
                        easing.overshoot: Theme.bounceOvershoot
                    }
                }
                Behavior on opacity {
                    enabled: root.animReady
                    NumberAnimation {
                        duration: Theme.fadeDuration
                        easing.type: Easing.OutCubic
                    }
                }
            }

            SettingsView {
                id: settingsView
                width: Math.max(963, workspace.width)
                height: Math.max(462, workspace.height)
                x: 0
                y: backend.activeTab === 1 ? 0 : 16
                opacity: backend.activeTab === 1 ? 1.0 : 0.0
                visible: opacity > 0.01
                enabled: backend.activeTab === 1

                onSaved: backend.activeTab = 0

                Behavior on y {
                    enabled: root.animReady
                    NumberAnimation {
                        duration: Theme.bounceDuration
                        easing.type: Easing.OutBack
                        easing.overshoot: Theme.bounceOvershoot
                    }
                }
                Behavior on opacity {
                    enabled: root.animReady
                    NumberAnimation {
                        duration: Theme.fadeDuration
                        easing.type: Easing.OutCubic
                    }
                }
            }
        }
    }
}
