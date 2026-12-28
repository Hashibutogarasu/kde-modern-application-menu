// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_module.h"

#include "domain/menu_endpoint.h"

#include <KPluginFactory>

K_PLUGIN_CLASS_WITH_JSON(MenuModule, "modernappmenu.json")

MenuModule::MenuModule(QObject *parent, const QVariantList &)
    : KDEDModule(parent)
    , m_service(modernappmenu::domain::menuEndpointBinding(), m_bindings, m_store, m_reloader)
{
    m_service.engage();
}

MenuModule::~MenuModule()
{
    m_service.release();
}

void MenuModule::activate()
{
    ++m_activations;
}

int MenuModule::activationCount() const
{
    return m_activations;
}

#include "menu_module.moc"
