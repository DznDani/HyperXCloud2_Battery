cmake_minimum_required(VERSION 3.22)

project(Cloud2BatteryMonitorUI VERSION 3.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    Qml
    Quick
    QuickControls2
    Svg
)

qt_standard_project_setup(REQUIRES 6.5)

qt_add_executable(Cloud2BatteryMonitorUI WIN32
    src/main.cpp
    src/HidHeadset.h
    src/HidHeadset.cpp
    src/SettingsManager.h
    src/SettingsManager.cpp
    src/TrayIconGenerator.h
    src/TrayIconGenerator.cpp
    src/WinDwmHelper.h
    src/WinDwmHelper.cpp
    src/AppController.h
    src/AppController.cpp
    libs/pugixml/pugixml.cpp
    assets/app.rc
)

set_source_files_properties(qml/Theme.qml PROPERTIES
    QT_QML_SINGLETON_TYPE TRUE
)

qt_add_qml_module(Cloud2BatteryMonitorUI
    URI HyperX
    VERSION 1.0
    QML_FILES
        qml/Main.qml
        qml/MonitorView.qml
        qml/SettingsView.qml
        qml/Theme.qml
        qml/components/CobaltPillButton.qml
        qml/components/CobaltColorSwatch.qml
        qml/components/CobaltCheckBox.qml
        qml/components/CobaltNumberField.qml
        qml/components/BatterySegmentsBar.qml
    RESOURCES
        assets/icons/nav-monitor-active.svg
        assets/icons/nav-monitor-inactive.svg
        assets/icons/nav-settings-active.svg
        assets/icons/nav-settings-inactive.svg
        assets/icons/nav-about.svg
        assets/icons/refresh.svg
        assets/icons/reset.svg
        assets/icons/checkmark.svg
        assets/fonts/SpaceGrotesk-Bold.ttf
        assets/fonts/Geist-Regular.ttf
        assets/fonts/Geist-SemiBold.ttf
        assets/fonts/SpaceMono-Regular.ttf
        assets/fonts/SpaceMono-Bold.ttf
)

target_include_directories(Cloud2BatteryMonitorUI PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    "${CMAKE_SOURCE_DIR}/libs/hidapi-win/include"
    "${CMAKE_SOURCE_DIR}/libs/pugixml"
)

target_link_libraries(Cloud2BatteryMonitorUI PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    Qt6::Qml
    Qt6::Quick
    Qt6::QuickControls2
    Qt6::Svg
    "${CMAKE_SOURCE_DIR}/libs/hidapi-win/x64/hidapi.lib"
    dwmapi
    advapi32
)

# Copy runtime DLL, default settings, and tray icons alongside executable
add_custom_command(TARGET Cloud2BatteryMonitorUI POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/libs/hidapi-win/x64/hidapi.dll"
        "$<TARGET_FILE_DIR:Cloud2BatteryMonitorUI>/hidapi.dll"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/Cloud2BatteryMonitorUI/settings.xml"
        "$<TARGET_FILE_DIR:Cloud2BatteryMonitorUI>/settings.xml"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/Cloud2BatteryMonitorUI/icons"
        "$<TARGET_FILE_DIR:Cloud2BatteryMonitorUI>/icons"
)
