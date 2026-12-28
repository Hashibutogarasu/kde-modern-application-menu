// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/super_key_service.h"
#include "infrastructure/config_original_binding_store.h"
#include "infrastructure/kconfig_menu_settings.h"
#include "infrastructure/kservice_app_source.h"
#include "infrastructure/kwin_binding_repository.h"
#include "infrastructure/kwin_reloader.h"
#include "infrastructure/search_shortcut.h"
#include "menu_controller.h"
#include "menu_window.h"

#include <KDEDModule>

#include <QVariantList>

class MenuModule : public KDEDModule
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "com.karasu256.modernappmenu")

public:
    MenuModule(QObject *parent, const QVariantList &args);
    ~MenuModule() override;

public Q_SLOTS:
    Q_SCRIPTABLE void activate();
    Q_SCRIPTABLE int activationCount() const;
    Q_SCRIPTABLE bool menuVisible() const;
    Q_SCRIPTABLE void configure(int hoverBrightness, const QString &backgroundMode, int animationDuration, const QString &primaryColor, const QString &secondaryColor);

private:
    modernappmenu::infrastructure::KWinBindingRepository m_bindings;
    modernappmenu::infrastructure::ConfigOriginalBindingStore m_store;
    modernappmenu::infrastructure::KWinReloader m_reloader;
    modernappmenu::application::SuperKeyService m_service;

    modernappmenu::infrastructure::KServiceAppSource m_apps;
    modernappmenu::infrastructure::KConfigMenuSettings m_settings;
    modernappmenu::presentation::MenuController m_controller;
    modernappmenu::presentation::MenuWindow m_window;
    modernappmenu::infrastructure::SearchShortcut m_search;
    int m_activations = 0;
};
