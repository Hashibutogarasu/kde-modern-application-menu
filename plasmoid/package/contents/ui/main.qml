// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import org.kde.plasma.core as PlasmaCore
import org.kde.plasma.plasma5support as P5Support
import org.kde.kirigami as Kirigami

PlasmoidItem {
    id: root

    readonly property string kded: "busctl --user call org.kde.kded6"
    readonly property string statusCommand: "sh -c \"busctl --user call org.kde.kded6 /kded org.kde.kded6 loadedModules | grep -q modernappmenu && printf true || printf false\""

    readonly property var backgroundModeIds: ["default", "blur", "frosted"]
    readonly property string iconName: Plasmoid.configuration.icon || "start-here-kde-symbolic"

    Layout.minimumWidth: Kirigami.Units.iconSizes.small
    Layout.minimumHeight: Kirigami.Units.iconSizes.small
    Layout.preferredWidth: Kirigami.Units.iconSizes.medium
    Layout.preferredHeight: Kirigami.Units.iconSizes.medium

    Plasmoid.icon: iconName
    toolTipMainText: i18n("Modern Applications Menu")

    function run(command) {
        executor.connectSource(command)
    }

    function openMenu() {
        const module = kded + " /modules/modernappmenu com.karasu256.modernappmenu"
        const primary = Plasmoid.configuration.primaryColor ? Plasmoid.configuration.primaryColor.replace("#", "") : "theme"
        const secondary = Plasmoid.configuration.secondaryColor ? Plasmoid.configuration.secondaryColor.replace("#", "") : "theme"
        const configure = module + " configure isiss " + Plasmoid.configuration.hoverBrightness + " " + backgroundModeIds[Plasmoid.configuration.backgroundMode] + " " + Plasmoid.configuration.animationDuration + " " + primary + " " + secondary
        run("sh -c \"" + configure + "; " + module + " activate\"")
    }

    Plasmoid.onActivated: openMenu()

    P5Support.DataSource {
        id: executor
        engine: "executable"

        onNewData: (source, data) => {
            disconnectSource(source)
            if (source === root.statusCommand) {
                moduleAction.checked = String(data.stdout).trim() === "true"
            }
        }
    }

    Timer {
        interval: 2000
        running: true
        repeat: true
        triggeredOnStart: true
        onTriggered: root.run(root.statusCommand)
    }

    CompactRepresentation {
        anchors.fill: parent
        icon: root.iconName
        onClicked: root.openMenu()
    }

    Plasmoid.contextualActions: [
        PlasmaCore.Action {
            id: moduleAction
            text: i18n("ModernAppMenu")
            icon.name: "view-app-grid"
            checkable: true
            onTriggered: {
                if (moduleAction.checked) {
                    root.run(root.kded + " /kded org.kde.kded6 setModuleAutoloading sb modernappmenu true")
                    root.run(root.kded + " /kded org.kde.kded6 loadModule s modernappmenu")
                } else {
                    root.run(root.kded + " /kded org.kde.kded6 setModuleAutoloading sb modernappmenu false")
                    root.run(root.kded + " /kded org.kde.kded6 unloadModule s modernappmenu")
                }
            }
        }
    ]
}
