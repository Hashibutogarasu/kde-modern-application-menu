// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls

Item {
    id: bar

    property string currentKey
    property string targetKey
    property int hoveredSlot: -1

    readonly property int slotCount: menu.indexKeys.length
    readonly property real slotHeight: slotCount > 0 ? height / slotCount : 0
    readonly property int currentSlot: menu.indexKeys.indexOf(currentKey)
    readonly property real currentPercent: slotCount > 0 && currentSlot >= 0 ? currentSlot / slotCount : 0
    readonly property real hoveredPercent: slotCount > 0 && hoveredSlot >= 0 ? hoveredSlot / slotCount : 0
    readonly property color primary: menu.primaryColor !== "" ? menu.primaryColor : palette.window
    readonly property color secondary: menu.secondaryColor !== "" ? menu.secondaryColor : palette.highlight
    readonly property color secondaryText: menu.secondaryColor !== "" ? (secondary.hslLightness > 0.5 ? "black" : "white") : palette.highlightedText
    readonly property color hoverColor: Qt.lighter(primary, 1 + menu.hoverBrightness / 100)

    signal jumpRequested(int row)

    function slotAt(y) {
        return Math.max(0, Math.min(slotCount - 1, Math.floor(y / (height / slotCount))))
    }

    function jumpAt(y) {
        if (slotCount === 0) {
            return
        }
        const key = menu.indexKeys[slotAt(y)]
        const row = menu.jumpRow(key)
        if (row >= 0) {
            bar.targetKey = key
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
        id: currentMarker

        visible: bar.currentSlot >= 0
        color: bar.secondary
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

                readonly property real coverage: currentMarker.visible && bar.slotHeight > 0
                    ? Math.max(0, 1 - Math.abs(currentMarker.y - index * bar.slotHeight) / bar.slotHeight)
                    : 0

                width: bar.width
                height: bar.slotHeight
                horizontalAlignment: Text.AlignHCenter
                verticalAlignment: Text.AlignVCenter
                text: modelData
                font.pixelSize: Math.max(8, Math.min(14, height * 0.8))
                font.bold: coverage > 0.5
                color: Qt.tint(palette.windowText, Qt.rgba(bar.secondaryText.r, bar.secondaryText.g, bar.secondaryText.b, coverage))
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
