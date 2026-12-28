// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "super_key_service.h"

#include "domain/ownership_plan.h"

namespace modernappmenu::application
{
SuperKeyService::SuperKeyService(domain::LauncherBinding own, BindingRepository &bindings, OriginalBindingStore &store, ShellReloader &reloader)
    : m_own(std::move(own))
    , m_bindings(bindings)
    , m_store(store)
    , m_reloader(reloader)
{
}

void SuperKeyService::engage()
{
    const auto plan = domain::planTakeover(m_bindings.current(), m_own);
    if (!plan.applyOwn) {
        return;
    }
    m_store.save(plan.remember);
    m_bindings.apply(m_own);
    m_reloader.reload();
}

void SuperKeyService::release()
{
    const auto plan = domain::planRelease(m_bindings.current(), m_store.load(), m_own);
    if (plan.restore) {
        m_bindings.apply(plan.restoreTo);
        m_reloader.reload();
    }
    m_store.clear();
}

bool SuperKeyService::isEngaged() const
{
    return m_bindings.current() == m_own;
}
}
