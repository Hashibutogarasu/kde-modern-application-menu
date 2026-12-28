// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root

    property bool open: false
    signal closed()
    signal dismissed()

    function resetState() {
        panel.forceActiveFocus()
        appList.reset()
    }

    onOpenChanged: {
        slideIn.stop()
        slideOut.stop()
        if (open) {
            slideIn.start()
        } else {
            slideOut.start()
        }
    }

    SystemPalette {
        id: palette
    }

    MouseArea {
        anchors.fill: parent
        onClicked: root.dismissed()
    }

    Rectangle {
        id: panel
        readonly property int offscreenX: -menu.panelWidth

        function reportGeometry() {
            menu.reportPanelGeometry(x, 0, width, height)
        }

        width: menu.panelWidth
        height: root.height
        x: offscreenX
        color: {
            const base = palette.window
            if (menu.primaryColor !== "") {
                return menu.primaryColor
            }
            if (menu.backgroundMode === "blur") {
                return Qt.rgba(base.r, base.g, base.b, 0.55)
            }
            if (menu.backgroundMode === "frosted") {
                return Qt.rgba(base.r, base.g, base.b, 0.6)
            }
            return base
        }

        onXChanged: reportGeometry()
        onWidthChanged: reportGeometry()
        onHeightChanged: reportGeometry()

        NumberAnimation {
            id: slideIn
            target: panel
            property: "x"
            to: 0
            duration: menu.animationDuration
            easing.type: Easing.InCubic
        }

        NumberAnimation {
            id: slideOut
            target: panel
            property: "x"
            to: panel.offscreenX
            duration: menu.animationDuration
            easing.type: Easing.OutCubic
            onFinished: root.closed()
        }

        Loader {
            anchors.fill: parent
            active: menu.backgroundMode === "frosted"
            source: "FrostedOverlay.qml"
        }

        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.AllButtons
        }

        ColumnLayout {
            anchors.fill: parent
            spacing: 0

            MenuHeader {
                Layout.fillWidth: true
                onSelectionMoved: step => appList.moveSelection(step)
                onSelectionActivated: appList.activateSelection()
            }

            RowLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                spacing: 0

                AppList {
                    id: appList
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    onActionTriggered: root.dismissed()
                }

                IndexBar {
                    id: indexBar

                    visible: menu.hasIndex
                    currentKey: appList.jumping ? indexBar.targetKey : menu.keyForRow(appList.topRow)
                    Layout.fillHeight: true
                    Layout.preferredWidth: 32
                    onJumpRequested: row => appList.scrollToRow(row)
                }
            }

            MenuFooter {
                Layout.fillWidth: true
                Layout.preferredHeight: 64
            }
        }

        Keys.onEscapePressed: root.dismissed()
        focus: true
    }
}
