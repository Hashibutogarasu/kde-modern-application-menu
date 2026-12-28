// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "ports.h"

namespace modernappmenu::application
{
class SuperKeyService
{
public:
    SuperKeyService(domain::LauncherBinding own, BindingRepository &bindings, OriginalBindingStore &store, ShellReloader &reloader);

    void engage();
    void release();
    bool isEngaged() const;

private:
    domain::LauncherBinding m_own;
    BindingRepository &m_bindings;
    OriginalBindingStore &m_store;
    ShellReloader &m_reloader;
};
}
