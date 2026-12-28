        PlasmaCore.Action {
            id: modernAppMenuAction
            text: "ModernAppMenu"
            icon.name: "view-app-grid"
            checkable: true
            onTriggered: modernAppMenuController.run(modernAppMenuAction.checked ? "enable" : "disable")
        },
