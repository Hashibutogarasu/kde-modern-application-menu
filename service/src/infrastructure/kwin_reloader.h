// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/ports.h"

namespace modernappmenu::infrastructure
{
class KWinReloader : public application::ShellReloader
{
public:
    void reload() override;
};
}
