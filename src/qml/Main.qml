import QtQuick
import QtQuick.Controls
import QtQuick.Controls.Material
import QtQuick.Layouts

ApplicationWindow {
    id: win
    width: 800; height: 600
    minimumWidth: 600; minimumHeight: 500
    visible: true
    title: feed.title + " · " + feed.subtitle
    color: "transparent"
    Material.theme: Material.Dark
    Material.accent: feed.accent

    property int revision: 0
    property string clockText: ""
    property color accent: feed.accent
    property real tileHeight: 180

    Connections { target: feed; function onChanged() { win.revision++ } }
    Timer {
        interval: 1000; running: true; repeat: true; triggeredOnStart: true
        onTriggered: win.clockText = new Date().toLocaleTimeString(Qt.locale(), "HH:mm:ss")
    }

    Shortcut { sequence: "Q"; onActivated: Qt.quit() }
    Shortcut { sequence: "Space"; onActivated: feed.startStop() }
    Shortcut { sequence: "R"; onActivated: feed.reset() }

    Rectangle {
        anchors.fill: parent
        radius: 22
        color: Qt.rgba(.018, .035, .055, feed.glass)
        border.color: "#31444d"
        clip: true

        // Glass effect - two soft light sources
        Rectangle {
            x: parent.width * .45; y: -400; width: 850; height: 850; radius: 425; opacity: .10
            gradient: Gradient {
                GradientStop { position: 0; color: win.accent }
                GradientStop { position: 1; color: "transparent" }
            }
        }
        Rectangle {
            x: -300; y: parent.height - 300; width: 750; height: 750; radius: 375; opacity: .08
            gradient: Gradient {
                GradientStop { position: 0; color: "#588bff" }
                GradientStop { position: 1; color: "transparent" }
            }
        }

        ColumnLayout {
            anchors.fill: parent; anchors.margins: 24; spacing: 16

            // Header
            RowLayout {
                Layout.fillWidth: true; spacing: 12
                Rectangle {
                    width: 42; height: 42; radius: 12; color: "#163136"; border.color: win.accent
                    Text {
                        anchors.centerIn: parent; text: "🍅"
                        font.pixelSize: 24
                    }
                }
                ColumnLayout {
                    spacing: 2
                    Text {
                        text: feed.title
                        font.pixelSize: 20; font.weight: Font.DemiBold; color: "#eff9ff"
                    }
                    Text {
                        text: feed.subtitle.toUpperCase()
                        font.pixelSize: 9; font.letterSpacing: 1.6; color: "#7898a5"
                    }
                }
                Item { Layout.fillWidth: true }
                Text {
                    text: win.clockText; color: "#9bb8c2"; font.family: "monospace"
                    font.pixelSize: 13
                }
            }

            // Tiles grid
            GridLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                columns: 2; rowSpacing: 12; columnSpacing: 12

                // Timer tile (large, spans 2 rows on left)
                Rectangle {
                    Layout.column: 0; Layout.row: 0; Layout.rowSpan: 2
                    Layout.fillHeight: true; Layout.preferredWidth: win.width * 0.45
                    radius: 16
                    color: Qt.rgba(.018, .035, .055, 0.6)
                    border.color: Qt.rgba(win.accent, 0.2)
                    border.width: 1

                    ColumnLayout {
                        anchors.fill: parent; anchors.margins: 20; spacing: 10
                        Text {
                            text: i18n.tr("Timer")
                            font.pixelSize: 14; font.weight: Font.Light; color: "#7898a5"
                        }
                        Text {
                            text: feed.card("timer").value
                            font.pixelSize: 72; font.weight: Font.Light; color: win.accent
                            font.family: "monospace"
                        }
                        Rectangle {
                            Layout.fillWidth: true; height: 3; radius: 1.5
                            color: "#163136"
                            Rectangle {
                                height: parent.height
                                width: parent.width * (feed.card("timer").level / 100)
                                color: win.accent
                                radius: 1.5
                            }
                        }
                        Text {
                            text: feed.card("timer").detail
                            font.pixelSize: 11; color: "#9bb8c2"
                        }
                        Item { Layout.fillHeight: true }
                    }
                }

                // Counter tile
                Rectangle {
                    Layout.column: 1; Layout.row: 0
                    Layout.fillWidth: true; Layout.preferredHeight: win.tileHeight
                    radius: 12
                    color: Qt.rgba(.018, .035, .055, 0.6)
                    border.color: Qt.rgba(win.accent, 0.2)
                    border.width: 1

                    ColumnLayout {
                        anchors.fill: parent; anchors.margins: 16; spacing: 8
                        Text {
                            text: i18n.tr("Sessions")
                            font.pixelSize: 12; font.weight: Font.Light; color: "#7898a5"
                        }
                        Text {
                            text: feed.card("counter").value
                            font.pixelSize: 48; font.weight: Font.Light; color: "#4fc3ff"
                        }
                        Text {
                            text: feed.card("counter").detail
                            font.pixelSize: 10; color: "#9bb8c2"
                        }
                        Item { Layout.fillHeight: true }
                    }
                }

                // Status tile
                Rectangle {
                    Layout.column: 1; Layout.row: 1
                    Layout.fillWidth: true; Layout.preferredHeight: win.tileHeight
                    radius: 12
                    color: Qt.rgba(.018, .035, .055, 0.6)
                    border.color: Qt.rgba(win.accent, 0.2)
                    border.width: 1

                    ColumnLayout {
                        anchors.fill: parent; anchors.margins: 16; spacing: 8
                        Text {
                            text: i18n.tr("Status")
                            font.pixelSize: 12; font.weight: Font.Light; color: "#7898a5"
                        }
                        Text {
                            text: feed.card("status").value
                            font.pixelSize: 32; font.weight: Font.DemiBold
                            color: feed.card("status").level > 50 ? "#ff6b6b" : "#6be38b"
                        }
                        Text {
                            text: feed.card("status").detail
                            font.pixelSize: 10; color: "#9bb8c2"
                        }
                        Item { Layout.fillHeight: true }
                    }
                }
            }

            // Control buttons
            RowLayout {
                Layout.fillWidth: true; spacing: 8
                Button {
                    text: feed.state === "idle" ? i18n.tr("Start") : i18n.tr("Pause")
                    highlighted: feed.state !== "idle"
                    onClicked: feed.startStop()
                    Layout.preferredWidth: 100
                }
                Button {
                    text: i18n.tr("Reset")
                    onClicked: feed.reset()
                    Layout.preferredWidth: 100
                }
                Item { Layout.fillWidth: true }
                Button {
                    text: i18n.tr("Settings")
                    onClicked: settings.open()
                    Layout.preferredWidth: 100
                }
            }
        }
    }

    // Settings popup
    Dialog {
        id: settings
        title: i18n.tr("Settings")
        anchors.centerIn: parent
        width: 300

        ColumnLayout {
            spacing: 12
            Text { text: i18n.tr("Work time (minutes)"); font.pixelSize: 11 }
            Slider {
                from: 5; to: 60; value: feed.workTime
                onMoved: feed.workTime = value
            }
            Text { text: i18n.tr("Break time (minutes)"); font.pixelSize: 11 }
            Slider {
                from: 1; to: 30; value: feed.breakTime
                onMoved: feed.breakTime = value
            }
        }

        footer: DialogButtonBox {
            Button { text: i18n.tr("Close"); onClicked: settings.close() }
        }
    }
}
