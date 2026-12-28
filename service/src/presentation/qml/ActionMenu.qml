// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import org.kde.kitemmodels as KItemModels
import org.kde.plasma.private.kicker as Kicker

Item {
    id: root

    property var actionList: null
    property var sourceModel: null
    property int currentRow: -1
    readonly property int actionCount: actionList ? actionList.length : 0
    readonly property int appCount: apps.count
    readonly property bool shown: popup.visible

    signal triggered()

    visible: false

    function locate(model, desktopId) {
        const favoriteRole = model.KItemModels.KRoleNames.role("favoriteId")
        for (let row = 0; row < model.count; ++row) {
            const favoriteId = String(model.data(model.index(row, 0), favoriteRole))
            if (favoriteId.substring(favoriteId.indexOf(":") + 1) === desktopId) {
                return row
            }
        }
        return -1
    }

    function populate(menu, list) {
        for (const entry of list) {
            if (entry.type === "separator") {
                menu.addItem(separatorComponent.createObject(menu))
            } else if (entry.subActions) {
                const subMenu = subMenuComponent.createObject(menu, { title: entry.text ?? "" })
                populate(subMenu, entry.subActions)
                menu.addMenu(subMenu)
            } else {
                menu.addItem(itemComponent.createObject(menu, { entry: entry }))
            }
        }
    }

    function clear() {
        for (let index = popup.count - 1; index >= 0; --index) {
            popup.takeItem(index).destroy()
        }
    }

    function open(desktopId, visualParent, x, y) {
        const candidates = [apps]
        for (let group = 0; group < apps.count; ++group) {
            const child = apps.modelForRow(group)
            if (child) {
                candidates.push(child)
            }
        }
        for (const model of candidates) {
            const row = locate(model, desktopId)
            if (row >= 0) {
                root.sourceModel = model
                root.currentRow = row
                root.actionList = model.data(model.index(row, 0), model.KItemModels.KRoleNames.role("actionList"))
                clear()
                populate(popup, root.actionList)
                popup.popup(visualParent, x, y)
                return
            }
        }
    }

    Kicker.RootModel {
        id: apps
        showAllApps: true
        showAllAppsCategorized: false
        showRecentApps: false
        showRecentDocs: false
        showRecentFolders: false
        showPowerSession: false
        showFavoritesPlaceholder: false
        flat: true
        sorted: false
        showSeparators: false
        autoPopulate: true
    }

    Menu {
        id: popup
        popupType: Popup.Item
    }

    Component {
        id: separatorComponent

        MenuSeparator {}
    }

    Component {
        id: subMenuComponent

        Menu {
            popupType: Popup.Item
        }
    }

    Component {
        id: itemComponent

        MenuItem {
            required property var entry

            text: entry.text ?? ""
            enabled: entry.type !== "title" && (entry.enabled ?? true)
            icon.name: String(entry.icon ?? "")
            checkable: entry.checkable ?? false
            checked: entry.checked ?? false

            onTriggered: {
                if (root.sourceModel.trigger(root.currentRow, entry.actionId, entry.actionArgument)) {
                    root.triggered()
                }
            }
        }
    }
}
