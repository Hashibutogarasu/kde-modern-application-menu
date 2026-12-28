// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

pragma ComponentBehavior: Bound

import QtQuick
import org.kde.kitemmodels as KItemModels
import org.kde.plasma.extras as PlasmaExtras
import org.kde.plasma.private.kicker as Kicker

Item {
    id: root

    property var actionList: null
    property int currentRow: -1

    signal triggered()

    visible: false

    function open(desktopId, visualParent) {
        const favoriteRole = apps.KItemModels.KRoleNames.role("favoriteId")
        const actionRole = apps.KItemModels.KRoleNames.role("actionList")
        for (let row = 0; row < apps.count; ++row) {
            const index = apps.index(row, 0)
            if (apps.data(index, favoriteRole) === "applications:" + desktopId) {
                root.currentRow = row
                root.actionList = apps.data(index, actionRole)
                popup.visualParent = visualParent
                popup.openRelative()
                return
            }
        }
    }

    Kicker.AppsModel {
        id: apps
        flat: true
        sorted: false
        showSeparators: false
        autoPopulate: true
    }

    PlasmaExtras.Menu {
        id: popup
        visualParent: null
        placement: PlasmaExtras.Menu.BottomPosedLeftAlignedPopup
    }

    Instantiator {
        active: root.actionList !== null
        model: root.actionList
        delegate: menuItemComponent
        onObjectAdded: (index, object) => popup.addMenuItem(object)
        onObjectRemoved: (index, object) => popup.removeMenuItem(object)
    }

    Component {
        id: menuComponent

        PlasmaExtras.Menu {}
    }

    Component {
        id: menuItemComponent

        PlasmaExtras.MenuItem {
            id: menuItem

            required property var modelData
            readonly property PlasmaExtras.Menu subMenu: modelData.subActions
                ? menuComponent.createObject(this, { visualParent: action }) as PlasmaExtras.Menu
                : null

            text: modelData.text ?? ""
            enabled: modelData.type !== "title" && (modelData.enabled ?? true)
            separator: modelData.type === "separator"
            section: modelData.type === "title"
            icon: modelData.icon ?? null
            checkable: modelData.checkable ?? false
            checked: modelData.checked ?? false

            readonly property Instantiator subInstantiator: Instantiator {
                active: menuItem.subMenu !== null
                model: menuItem.modelData.subActions
                delegate: menuItemComponent
                onObjectAdded: (index, object) => menuItem.subMenu.addMenuItem(object)
                onObjectRemoved: (index, object) => menuItem.subMenu.removeMenuItem(object)
            }

            onClicked: {
                if (apps.trigger(root.currentRow, modelData.actionId, modelData.actionArgument)) {
                    root.triggered()
                }
            }
        }
    }
}
