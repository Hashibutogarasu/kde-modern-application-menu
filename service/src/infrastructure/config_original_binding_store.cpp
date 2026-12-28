// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "config_original_binding_store.h"

#include <KConfigGroup>

namespace modernappmenu::infrastructure
{
namespace
{
const QString groupName = QStringLiteral("Original");
}

ConfigOriginalBindingStore::ConfigOriginalBindingStore(const QString &configFile)
    : m_config(configFile)
{
}

std::optional<domain::Binding> ConfigOriginalBindingStore::load() const
{
    m_config.reparseConfiguration();
    const KConfigGroup group = m_config.group(groupName);
    if (!group.readEntry("Saved", false)) {
        return std::nullopt;
    }
    if (!group.readEntry("Present", false)) {
        return domain::Binding(std::nullopt);
    }
    return domain::Binding(domain::LauncherBinding(group.readEntry("Binding", QStringList())));
}

void ConfigOriginalBindingStore::save(const domain::Binding &binding)
{
    KConfigGroup group = m_config.group(groupName);
    group.writeEntry("Saved", true);
    group.writeEntry("Present", binding.has_value());
    if (binding) {
        group.writeEntry("Binding", binding->parts());
    } else {
        group.deleteEntry("Binding");
    }
    m_config.sync();
}

void ConfigOriginalBindingStore::clear()
{
    m_config.deleteGroup(groupName);
    m_config.sync();
}
}
