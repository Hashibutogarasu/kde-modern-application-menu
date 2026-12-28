    P5Support.DataSource {
        id: modernAppMenuController
        engine: "executable"

        function run(command) {
            connectSource("@ctl@ " + command)
        }

        onNewData: (source, data) => {
            disconnectSource(source)
            if (source.endsWith(" status")) {
                modernAppMenuAction.checked = String(data.stdout).trim() === "true"
            }
        }
    }

    Timer {
        interval: 2000
        running: true
        repeat: true
        triggeredOnStart: true
        onTriggered: modernAppMenuController.run("status")
    }

