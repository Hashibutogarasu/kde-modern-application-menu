// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts

import org.kde.kquickcontrols as KQuickControls

RowLayout {
    id: root

    property string value
    property color themeColor

    signal edited(string value)

    KQuickControls.ColorButton {
        showAlphaChannel: true
        color: root.value !== "" ? root.value : root.themeColor
        onAccepted: color => root.edited(color.toString())
    }

    QQC2.TextField {
        placeholderText: i18n("Default")
        text: root.value
        validator: RegularExpressionValidator {
            regularExpression: /^#?([0-9a-fA-F]{6}|[0-9a-fA-F]{8})?$/
        }
        onEditingFinished: root.edited(text === "" || text.startsWith("#") ? text : "#" + text)
    }

    QQC2.Button {
        text: i18n("Reset to Default")
        icon.name: "edit-clear"
        enabled: root.value !== ""
        onClicked: root.edited("")
    }
}
