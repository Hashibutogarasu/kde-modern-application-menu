// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import org.kde.kirigami as Kirigami

IUIComponent {
    id: root

    readonly property bool searchActive: searchField.activeFocus

    signal selectionMoved(int step)
    signal selectionActivated()

    implicitWidth: row.implicitWidth
    implicitHeight: row.implicitHeight

    function activateSearch() {
        searchField.forceActiveFocus()
    }

    function reset() {
        searchField.text = ""
    }

    SystemPalette {
        id: palette
    }

    RowLayout {
        id: row

        anchors.fill: parent
        spacing: 12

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
            onAccepted: root.selectionActivated()

            Keys.onEscapePressed: event => {
                text = ""
                event.accepted = true
            }

            Keys.onPressed: event => {
                if (event.matches(StandardKey.MoveToNextLine)) {
                    root.selectionMoved(1)
                    event.accepted = true
                } else if (event.matches(StandardKey.MoveToPreviousLine)) {
                    root.selectionMoved(-1)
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
}
