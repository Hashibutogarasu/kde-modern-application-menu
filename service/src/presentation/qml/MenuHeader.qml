// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

RowLayout {
    spacing: 12

    signal selectionMoved(int step)
    signal selectionActivated()

    SystemPalette {
        id: palette
    }

    Item {
        Layout.margins: 12
        Layout.preferredWidth: 48
        Layout.preferredHeight: 48

        Image {
            id: face
            anchors.fill: parent
            source: menu.userIconPath ? "file://" + menu.userIconPath : ""
            fillMode: Image.PreserveAspectCrop
            visible: status === Image.Ready
            smooth: true
        }

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: palette.mid
            visible: face.status !== Image.Ready

            Label {
                anchors.centerIn: parent
                text: menu.userName.length > 0 ? menu.userName.charAt(0).toUpperCase() : ""
            }
        }
    }

    Kirigami.SearchField {
        id: searchField

        Layout.fillWidth: true
        onTextChanged: menu.searchText = text
        onAccepted: selectionActivated()

        Keys.onPressed: event => {
            if (event.matches(StandardKey.MoveToNextLine)) {
                selectionMoved(1)
                event.accepted = true
            } else if (event.matches(StandardKey.MoveToPreviousLine)) {
                selectionMoved(-1)
                event.accepted = true
            }
        }

        Connections {
            target: menu

            function onFocusSearchRequested() {
                searchField.forceActiveFocus()
                searchField.selectAll()
            }

            function onSearchTextChanged() {
                if (menu.searchText !== searchField.text) {
                    searchField.text = menu.searchText
                }
            }
        }
    }

    ComboBox {
        Layout.margins: 12
        model: menu.sortModeLabels
        currentIndex: menu.sortModeIndex
        onActivated: index => menu.sortModeIndex = index
    }
}
