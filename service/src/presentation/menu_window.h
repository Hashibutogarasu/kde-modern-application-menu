// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "menu_controller.h"

#include <QObject>
#include <QQuickView>

#include <memory>

namespace LayerShellQt
{
class Window;
}

namespace modernappmenu::presentation
{
class MenuWindow : public QObject
{
    Q_OBJECT

public:
    MenuWindow(MenuController &controller, const application::MenuSettings &settings, QObject *parent = nullptr);

    void toggle();
    void ensureOpen();
    bool isVisible() const;

private Q_SLOTS:
    void onClosedByQml();
    void onDismissed();

private:
    void open();
    void close();
    void ensureView();
    void applyGeometry();
    void applyBlur();

    MenuController &m_controller;
    const application::MenuSettings &m_settings;
    std::unique_ptr<QQuickView> m_view;
    LayerShellQt::Window *m_layer = nullptr;
    bool m_open = false;
    bool m_activated = false;
};
}
