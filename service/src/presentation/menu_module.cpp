// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_module.h"

#include "domain/menu_endpoint.h"

#include <KPluginFactory>

K_PLUGIN_CLASS_WITH_JSON(MenuModule, "modernappmenu.json")

MenuModule::MenuModule(QObject *parent, const QVariantList &)
    : KDEDModule(parent)
    , m_service(modernappmenu::domain::menuEndpointBinding(), m_bindings, m_store, m_reloader)
    , m_controller(m_apps, m_settings)
    , m_window(m_controller, m_settings)
{
    m_service.engage();
    connect(&m_search, &modernappmenu::infrastructure::SearchShortcut::activated, this, [this] {
        m_window.ensureOpen();
        m_controller.requestSearchFocus();
    });
}

MenuModule::~MenuModule()
{
    m_service.release();
}

void MenuModule::activate()
{
    ++m_activations;
    m_window.toggle();
}

bool MenuModule::menuVisible() const
{
    return m_window.isVisible();
}

void MenuModule::configure(int hoverBrightness, const QString &backgroundMode, int animationDuration, const QString &primaryColor, const QString &secondaryColor)
{
    m_controller.configureAppearance(hoverBrightness, backgroundMode, animationDuration, primaryColor, secondaryColor);
}

int MenuModule::activationCount() const
{
    return m_activations;
}

#include "menu_module.moc"
