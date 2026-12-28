// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls

Item {
    id: root

    readonly property int itemHeight: 52
    readonly property int itemSpacing: 6
    readonly property int topRow: Math.max(0, Math.min(list.count - 1, Math.floor((list.contentY + list.topMargin) / (itemHeight + itemSpacing))))

    readonly property real maxScroll: Math.max(-list.topMargin, list.count * (itemHeight + itemSpacing) - itemSpacing + list.bottomMargin - list.height)
    readonly property real scrollPosition: list.contentY
    readonly property real viewHeight: list.height
    property bool indexJump: false
    readonly property bool jumping: scrollAnimation.running && indexJump

    signal actionTriggered()

    function reset() {
        scrollAnimation.stop()
        list.currentIndex = -1
        list.contentY = -list.topMargin
    }

    function moveSelection(step) {
        if (list.count === 0) {
            return
        }
        const start = list.currentIndex < 0 ? (step > 0 ? -1 : list.count) : list.currentIndex
        list.currentIndex = Math.max(0, Math.min(list.count - 1, start + step))
        revealCurrent()
    }

    function revealCurrent() {
        if (list.currentIndex < 0) {
            return
        }
        const step = itemHeight + itemSpacing
        const itemTop = list.currentIndex * step
        const itemBottom = itemTop + itemHeight
        const minY = -list.topMargin
        const current = scrollAnimation.running ? scrollAnimation.to : list.contentY
        let target = current
        if (itemTop - list.topMargin < current) {
            target = itemTop - list.topMargin
        } else if (itemBottom + list.bottomMargin > current + list.height) {
            target = itemBottom + list.bottomMargin - list.height
        }
        target = Math.max(minY, Math.min(maxScroll, target))
        if (target !== current) {
            scrollTo(target, false)
        }
    }

    function activateSelection() {
        if (list.count > 0) {
            menu.launch(Math.max(0, list.currentIndex))
        }
    }

    function resetSelection() {
        list.currentIndex = menu.searchText.length > 0 ? 0 : -1
    }

    Connections {
        target: menu

        function onSearchTextChanged() {
            root.resetSelection()
        }
    }

    Connections {
        target: menu.apps

        function onModelReset() {
            root.resetSelection()
        }
    }

    function scrollTo(y, fromIndex) {
        indexJump = fromIndex
        scrollAnimation.to = y
        scrollAnimation.restart()
    }

    function scrollToRow(row) {
        scrollTo(Math.min(maxScroll, row * (itemHeight + itemSpacing)), true)
    }

    ActionMenu {
        id: actionMenu
        objectName: "actionMenu"
        onTriggered: root.actionTriggered()
    }

    ScrollBar {
        id: scrollBar

        x: 8
        y: list.y
        width: 8
        height: list.height
        orientation: Qt.Vertical
        policy: list.contentHeight > list.height ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
        size: list.visibleArea.heightRatio
        position: list.visibleArea.yPosition
        onPositionChanged: {
            if (pressed) {
                list.contentY = position * list.contentHeight - list.topMargin
            }
        }
    }

    ListView {
        id: list

        anchors.fill: parent
        anchors.leftMargin: 24
        clip: true
        spacing: root.itemSpacing
        leftMargin: 6
        rightMargin: 12
        topMargin: 6
        bottomMargin: 6
        model: menu.apps
        boundsBehavior: Flickable.StopAtBounds
        activeFocusOnTab: true
        keyNavigationEnabled: false
        highlightFollowsCurrentItem: false

        Keys.onUpPressed: root.moveSelection(-1)
        Keys.onDownPressed: root.moveSelection(1)
        Keys.onReturnPressed: root.activateSelection()
        Keys.onEnterPressed: root.activateSelection()

        Motion {
            id: scrollAnimation
            target: list
            property: "contentY"
        }

        delegate: ItemDelegate {
            id: delegate

            required property int index
            required property string name
            required property string iconName
            required property string desktopId

            width: ListView.view.width - ListView.view.leftMargin - ListView.view.rightMargin
            height: root.itemHeight
            text: name
            icon.name: iconName
            icon.width: 32
            icon.height: 32
            leftPadding: 12
            spacing: 12
            display: AbstractButton.TextBesideIcon
            highlighted: ListView.isCurrentItem
            focusPolicy: Qt.NoFocus
            onClicked: menu.launch(index)

            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.RightButton
                onClicked: mouse => actionMenu.open(delegate.desktopId, delegate, mouse.x, mouse.y)
            }
        }
    }
}
