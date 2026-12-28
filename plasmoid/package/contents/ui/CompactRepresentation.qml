// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick
import org.kde.kirigami as Kirigami

Item {
    id: root

    property string icon
    readonly property bool pathIcon: icon.startsWith("/")

    signal clicked()

    implicitWidth: Kirigami.Units.iconSizes.medium
    implicitHeight: Kirigami.Units.iconSizes.medium

    Kirigami.Icon {
        anchors.fill: parent
        visible: !root.pathIcon
        source: root.icon
        active: mouse.containsMouse
    }

    Image {
        anchors.fill: parent
        visible: root.pathIcon
        fillMode: Image.PreserveAspectFit
        source: root.pathIcon ? "file:" + root.icon.split("/").map(encodeURIComponent).join("/") : ""
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        onClicked: root.clicked()
    }
}
