// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

import QtQuick

Item {
    Canvas {
        id: noise

        property string dataUrl

        width: 96
        height: 96
        opacity: 0

        onPaint: {
            const context = getContext("2d")
            const image = context.createImageData(width, height)
            for (let i = 0; i < image.data.length; i += 4) {
                const value = Math.random() * 255
                image.data[i] = value
                image.data[i + 1] = value
                image.data[i + 2] = value
                image.data[i + 3] = 26
            }
            context.putImageData(image, 0, 0)
            dataUrl = toDataURL()
        }

        Component.onCompleted: requestPaint()
    }

    Image {
        anchors.fill: parent
        source: noise.dataUrl
        fillMode: Image.Tile
    }

    Rectangle {
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        width: 1
        color: "#55ffffff"
    }
}
