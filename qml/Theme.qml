pragma Singleton
import QtQuick

QtObject {
    // Core HyperX Cobalt Utility palette
    readonly property color electricCobalt: "#1628FF"
    readonly property color cobaltSurface: "#2E3EFF"
    readonly property color cobaltHover: "#3B4BFF"
    readonly property color cobaltBorder: "#6B78FF"
    readonly property color cobaltMutedText: "#E0E4FF"

    readonly property color pureWhite: "#FFFFFF"
    readonly property color pureWhiteHover: "#F4F2FF"
    readonly property color deepInk: "#1A1B26"
    readonly property color mutedInk: "#444557"

    readonly property color fieldFill: "#F4F2FF"
    readonly property color fieldBorder: "#C5C5DA"
    readonly property color checkboxBorder: "#757589"
    readonly property color checkboxChecked: "#0011CA"

    // Typography families (updated dynamically from QFontDatabase in Main.qml)
    property string fontDisplay: "Space Grotesk"
    property string fontUi: "Geist"
    property string fontMono: "Space Mono"

    // Motion tokens
    readonly property int stateDuration: 100
    readonly property int fadeDuration: 180
    readonly property int bounceDuration: 240
    readonly property real bounceOvershoot: 0.45

    function icon(fileName) {
        return Qt.resolvedUrl("../assets/icons/" + fileName)
    }
}
