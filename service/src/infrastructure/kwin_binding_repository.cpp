// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "kwin_binding_repository.h"

#include <KConfigGroup>

namespace modernappmenu::infrastructure
{
namespace
{
const QString groupName = QStringLiteral("ModifierOnlyShortcuts");
const QString keyName = QStringLiteral("Meta");
}

KWinBindingRepository::KWinBindingRepository(const QString &configFile)
    : m_config(configFile)
{
}

domain::Binding KWinBindingRepository::current() const
{
    m_config.reparseConfiguration();
    const KConfigGroup group = m_config.group(groupName);
    if (!group.hasKey(keyName)) {
        return std::nullopt;
    }
    return domain::LauncherBinding(group.readEntry(keyName, QStringList()));
}

void KWinBindingRepository::apply(const domain::Binding &binding)
{
    KConfigGroup group = m_config.group(groupName);
    if (binding) {
        group.writeEntry(keyName, binding->parts());
    } else {
        group.deleteEntry(keyName);
    }
    m_config.sync();
}
}
