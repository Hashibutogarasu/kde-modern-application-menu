// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/menu_ports.h"

namespace modernappmenu::infrastructure
{
class KServiceAppSource : public application::AppSource
{
public:
    QList<domain::AppEntry> all() const override;
};
}
