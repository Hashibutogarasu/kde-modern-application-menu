// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/ports.h"

#include <KConfig>

namespace modernappmenu::infrastructure
{
class KWinBindingRepository : public application::BindingRepository
{
public:
    explicit KWinBindingRepository(const QString &configFile = QStringLiteral("kwinrc"));

    domain::Binding current() const override;
    void apply(const domain::Binding &binding) override;

private:
    mutable KConfig m_config;
};
}
