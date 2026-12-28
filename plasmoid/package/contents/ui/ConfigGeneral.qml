// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Controls as QQC2
import QtQuick.Layouts

import org.kde.iconthemes as KIconThemes
import org.kde.kcmutils as KCM
import org.kde.kirigami as Kirigami
import org.kde.plasma.plasmoid

KCM.SimpleKCM {
    id: root

    readonly property string defaultIcon: "start-here-kde-symbolic"
    readonly property int defaultHoverBrightness: 50
    readonly property int defaultAnimationDuration: 220
    readonly property int defaultBackgroundMode: 0

    property string cfg_icon: Plasmoid.configuration.icon
    property alias cfg_hoverBrightness: hoverBrightness.value
    property alias cfg_animationDuration: animationDuration.value
    property int cfg_backgroundMode: Plasmoid.configuration.backgroundMode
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

        RowLayout {
            Kirigami.FormData.label: i18n("Index hover:")

            QQC2.SpinBox {
                id: hoverBrightness

                from: 0
                to: 100
                stepSize: 5
                textFromValue: value => i18nc("@item:valuesuffix", "%1%", value)
                valueFromText: text => parseInt(text)
                value: Plasmoid.configuration.hoverBrightness
            }

            QQC2.Button {
                text: i18n("Reset to Default")
                icon.name: "edit-clear"
                enabled: hoverBrightness.value !== root.defaultHoverBrightness
                onClicked: hoverBrightness.value = root.defaultHoverBrightness
            }
        }

        RowLayout {
            Kirigami.FormData.label: i18n("Ease in/out duration:")

            QQC2.SpinBox {
                id: animationDuration

                from: 0
                to: 2000
                stepSize: 20
                textFromValue: value => i18nc("@item:valuesuffix", "%1 ms", value)
                valueFromText: text => parseInt(text)
                value: Plasmoid.configuration.animationDuration
            }

            QQC2.Button {
                text: i18n("Reset to Default")
                icon.name: "edit-clear"
                enabled: animationDuration.value !== root.defaultAnimationDuration
                onClicked: animationDuration.value = root.defaultAnimationDuration
            }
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

        RowLayout {
            Kirigami.FormData.label: i18n("Background:")

            QQC2.ComboBox {
                id: backgroundMode

                model: [i18n("Default"), i18n("Blur"), i18n("Frosted glass")]
                currentIndex: root.cfg_backgroundMode
                onActivated: index => root.cfg_backgroundMode = index
            }

            QQC2.Button {
                text: i18n("Reset to Default")
                icon.name: "edit-clear"
                enabled: root.cfg_backgroundMode !== root.defaultBackgroundMode
                onClicked: root.cfg_backgroundMode = root.defaultBackgroundMode
            }
        }
    }
}
