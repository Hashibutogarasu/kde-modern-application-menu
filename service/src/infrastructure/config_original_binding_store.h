// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/ports.h"

#include <KConfig>

namespace modernappmenu::infrastructure
{
class ConfigOriginalBindingStore : public application::OriginalBindingStore
{
public:
    explicit ConfigOriginalBindingStore(const QString &configFile = QStringLiteral("modernappmenurc"));

    std::optional<domain::Binding> load() const override;
    void save(const domain::Binding &binding) override;
    void clear() override;

private:
    mutable KConfig m_config;
};
}
