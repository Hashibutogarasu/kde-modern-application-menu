// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RowLayout {
    spacing: 4

    component FooterButton : ToolButton {
        required property string tip

        display: AbstractButton.IconOnly
        ToolTip.text: tip
        ToolTip.delay: 500
        ToolTip.visible: hovered
    }

    Item {
        Layout.preferredWidth: 8
    }

    FooterButton {
        icon.name: "system-shutdown"
        tip: menu.shutdownTooltip
        onClicked: menu.shutdown()
    }

    FooterButton {
        icon.name: "system-log-out"
        tip: menu.logoutTooltip
        onClicked: menu.logout()
    }

    FooterButton {
        icon.name: "system-switch-user"
        tip: menu.switchUserTooltip
        onClicked: menu.switchUser()
    }

    Item {
        Layout.fillWidth: true
    }
}
