// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls as QQC2

import org.kde.iconthemes as KIconThemes
import org.kde.kcmutils as KCM
import org.kde.kirigami as Kirigami
import org.kde.plasma.plasmoid

KCM.SimpleKCM {
    id: root

    readonly property string defaultIcon: "start-here-kde-symbolic"

    property string cfg_icon: Plasmoid.configuration.icon
    property alias cfg_hoverBrightness: hoverBrightness.value
    property alias cfg_animationDuration: animationDuration.value
    property string cfg_backgroundMode: Plasmoid.configuration.backgroundMode
    property string cfg_primaryColor: Plasmoid.configuration.primaryColor
    property string cfg_secondaryColor: Plasmoid.configuration.secondaryColor

    Kirigami.FormLayout {
        QQC2.Button {
            id: iconButton

            Kirigami.FormData.label: i18n("Icon:")

            implicitWidth: Kirigami.Units.iconSizes.large + Kirigami.Units.largeSpacing * 2
            implicitHeight: implicitWidth

            QQC2.ToolTip.text: root.cfg_icon
            QQC2.ToolTip.visible: hovered

            KIconThemes.IconDialog {
                id: iconDialog

                onAccepted: root.cfg_icon = iconName || root.defaultIcon
            }

            Kirigami.Icon {
                anchors.centerIn: parent
                width: Kirigami.Units.iconSizes.large
                height: width
                visible: !root.cfg_icon.startsWith("/")
                source: root.cfg_icon
            }

            Image {
                anchors.centerIn: parent
                width: Kirigami.Units.iconSizes.large
                height: width
                visible: root.cfg_icon.startsWith("/")
                fillMode: Image.PreserveAspectFit
                source: root.cfg_icon.startsWith("/") ? "file:" + root.cfg_icon.split("/").map(encodeURIComponent).join("/") : ""
            }

            onClicked: iconMenu.open()

            QQC2.Menu {
                id: iconMenu

                y: parent.height

                QQC2.MenuItem {
                    text: i18n("Choose…")
                    icon.name: "document-open-folder"
                    onClicked: iconDialog.open()
                }

                QQC2.MenuItem {
                    text: i18n("Reset to Default Icon")
                    icon.name: "edit-clear"
                    enabled: root.cfg_icon !== root.defaultIcon
                    onClicked: root.cfg_icon = root.defaultIcon
                }
            }
        }

        QQC2.SpinBox {
            id: hoverBrightness

            Kirigami.FormData.label: i18n("Index hover:")

            from: 0
            to: 100
            stepSize: 5
            textFromValue: value => i18nc("@item:valuesuffix", "%1%", value)
            valueFromText: text => parseInt(text)
            value: Plasmoid.configuration.hoverBrightness
        }

        QQC2.SpinBox {
            id: animationDuration

            Kirigami.FormData.label: i18n("Ease in/out duration:")

            from: 0
            to: 2000
            stepSize: 20
            textFromValue: value => i18nc("@item:valuesuffix", "%1 ms", value)
            valueFromText: text => parseInt(text)
            value: Plasmoid.configuration.animationDuration
        }

        ColorRow {
            Kirigami.FormData.label: i18n("Primary color:")

            value: root.cfg_primaryColor
            themeColor: Kirigami.Theme.backgroundColor
            onEdited: value => root.cfg_primaryColor = value
        }

        ColorRow {
            Kirigami.FormData.label: i18n("Secondary color:")

            value: root.cfg_secondaryColor
            themeColor: Kirigami.Theme.highlightColor
            onEdited: value => root.cfg_secondaryColor = value
        }

        QQC2.ComboBox {
            id: backgroundMode

            Kirigami.FormData.label: i18n("Background:")

            textRole: "text"
            valueRole: "value"
            model: [
                { text: i18n("Default"), value: "default" },
                { text: i18n("Blur"), value: "blur" },
                { text: i18n("Frosted glass"), value: "frosted" }
            ]
            currentIndex: indexOfValue(root.cfg_backgroundMode)
            onActivated: root.cfg_backgroundMode = currentValue
        }
    }
}
