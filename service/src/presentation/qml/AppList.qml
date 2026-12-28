// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls

IUIComponent {
    id: root

    readonly property int itemHeight: 52
    readonly property int itemSpacing: 6
    readonly property int topRow: Math.max(0, Math.min(list.count - 1, Math.floor((list.contentY + list.topMargin) / (itemHeight + itemSpacing))))

    readonly property real maxScroll: Math.max(-list.topMargin, list.count * (itemHeight + itemSpacing) - itemSpacing + list.bottomMargin - list.height)
    readonly property bool listFocused: list.activeFocus
    readonly property int selectedIndex: list.currentIndex
    readonly property bool currentItemVisible: {
        const item = list.itemAtIndex(list.currentIndex)
        return item !== null && item.y >= list.contentY && item.y + item.height <= list.contentY + list.height
    }
    property bool indexJump: false
    readonly property bool jumping: scrollAnimation.running && indexJump

    signal actionTriggered()
    signal focusGained()

    property bool engaged: false

    function reset() {
        scrollAnimation.stop()
        clearSelection()
        list.contentY = -list.topMargin
    }

    function clearSelection() {
        list.currentIndex = -1
        engaged = false
    }

    function moveSelection(step) {
        if (list.count === 0) {
            return
        }
        const start = list.currentIndex < 0 ? (step > 0 ? -1 : list.count) : list.currentIndex
        const next = Math.max(0, Math.min(list.count - 1, start + step))
        list.currentIndex = next
    }

    function movePage(direction) {
        moveSelection(direction * Math.max(1, Math.floor(list.height / (itemHeight + itemSpacing))))
    }

    readonly property list<KeyAction> keyActions: [
        KeyAction { standardKey: StandardKey.MoveToNextLine; step: 1 },
        KeyAction { standardKey: StandardKey.MoveToPreviousLine; step: -1 },
        KeyAction { standardKey: StandardKey.MoveToNextPage; page: 1 },
        KeyAction { standardKey: StandardKey.MoveToPreviousPage; page: -1 },
        KeyAction { standardKey: StandardKey.MoveToNextChar; step: 1; onlyWhenTextIsEmpty: true },
        KeyAction { standardKey: StandardKey.MoveToPreviousChar; step: -1; onlyWhenTextIsEmpty: true }
    ]

    function handleKey(event, textIsEmpty) {
        for (const action of keyActions) {
            if (event.matches(action.standardKey) && (textIsEmpty || !action.onlyWhenTextIsEmpty)) {
                if (action.page !== 0) {
                    movePage(action.page)
                } else {
                    moveSelection(action.step)
                }
                event.accepted = true
                return
            }
        }
    }

    function revealCurrent() {
        if (list.currentIndex < 0) {
            return
        }
        const shown = list.contentY
        const wasRunning = scrollAnimation.running
        const current = wasRunning ? scrollAnimation.to : shown
        scrollAnimation.stop()
        list.contentY = current
        list.positionViewAtIndex(list.currentIndex, ListView.Contain)
        const target = list.contentY
        list.contentY = shown
        if (target !== shown || wasRunning) {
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

    SystemPalette {
        id: systemPalette
    }

    Rectangle {
        z: 1
        anchors.fill: parent
        anchors.leftMargin: 24
        color: "transparent"
        radius: 4
        border.width: 2
        border.color: systemPalette.highlight
        visible: root.engaged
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

        onCurrentIndexChanged: root.revealCurrent()

        onActiveFocusChanged: {
            if (activeFocus) {
                root.focusGained()
            }
        }

        Keys.onPressed: event => root.handleKey(event, true)
        Keys.onReturnPressed: root.activateSelection()
        Keys.onEnterPressed: root.activateSelection()

        Motion {
            id: scrollAnimation
            target: list
            property: "contentY"
            easing.type: root.indexJump ? Easing.InOutCubic : Easing.OutCubic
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
