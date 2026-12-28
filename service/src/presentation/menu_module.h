// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/super_key_service.h"
#include "infrastructure/config_original_binding_store.h"
#include "infrastructure/kwin_binding_repository.h"
#include "infrastructure/kwin_reloader.h"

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

private:
    modernappmenu::infrastructure::KWinBindingRepository m_bindings;
    modernappmenu::infrastructure::ConfigOriginalBindingStore m_store;
    modernappmenu::infrastructure::KWinReloader m_reloader;
    modernappmenu::application::SuperKeyService m_service;
    int m_activations = 0;
};
