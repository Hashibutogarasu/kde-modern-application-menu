// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls

Item {
    id: bar

    property string currentKey
    property int hoveredSlot: -1

    readonly property int slotCount: menu.indexKeys.length
    readonly property real slotHeight: slotCount > 0 ? height / slotCount : 0
    readonly property int currentSlot: menu.indexKeys.indexOf(currentKey)
    readonly property real currentPercent: slotCount > 0 && currentSlot >= 0 ? currentSlot / slotCount : 0
    readonly property real hoveredPercent: slotCount > 0 && hoveredSlot >= 0 ? hoveredSlot / slotCount : 0
    readonly property color backgroundBase: menu.backgroundColor !== "" ? menu.backgroundColor : palette.window
    readonly property color hoverColor: Qt.lighter(backgroundBase, 1 + menu.hoverBrightness / 100)

    signal jumpRequested(int row)

    function slotAt(y) {
        return Math.max(0, Math.min(slotCount - 1, Math.floor(y / (height / slotCount))))
    }

    function jumpAt(y) {
        if (slotCount === 0) {
            return
        }
        const row = menu.jumpRow(menu.indexKeys[slotAt(y)])
        if (row >= 0) {
            bar.jumpRequested(row)
        }
    }

    SystemPalette {
        id: palette
    }

    component Marker: Item {
        property color color

        x: bar.width / 2 - height / 2
        width: bar.width - x
        height: bar.slotHeight

        Rectangle {
            anchors.fill: parent
            radius: parent.height / 2
            color: parent.color
        }

        Rectangle {
            anchors.top: parent.top
            anchors.right: parent.right
            anchors.bottom: parent.bottom
            width: parent.width / 2
            color: parent.color
        }
    }

    Marker {
        visible: bar.hoveredSlot >= 0 && bar.hoveredSlot !== bar.currentSlot
        color: bar.hoverColor
        y: bar.hoveredPercent * bar.height
    }

    Marker {
        visible: bar.currentSlot >= 0
        color: palette.highlight
        y: bar.currentPercent * bar.height

        Behavior on y {
            NumberAnimation {
                duration: menu.animationDuration
                easing.type: Easing.InOutCubic
            }
        }
    }

    Column {
        anchors.fill: parent

        Repeater {
            model: menu.indexKeys

            Label {
                required property int index
                required property string modelData

                readonly property bool current: modelData === bar.currentKey

                width: bar.width
                height: bar.slotHeight
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                text: modelData
                font.pixelSize: Math.max(8, Math.min(14, height * 0.8))
                font.bold: current
                color: current ? palette.highlightedText : palette.windowText
            }
        }
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        onPressed: mouse => bar.jumpAt(mouse.y)
        onExited: bar.hoveredSlot = -1
        onPositionChanged: mouse => {
            bar.hoveredSlot = bar.slotAt(mouse.y)
            if (pressed) {
                bar.jumpAt(mouse.y)
            }
        }
    }
}
