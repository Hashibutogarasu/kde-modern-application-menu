// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "domain/app_ordering.h"
#include "menu_ports.h"

namespace modernappmenu::application
{
struct MenuListing {
    QList<domain::AppEntry> entries;
    QList<domain::IndexSlot> slots;
    QStringList indexKeys;
    bool hasIndex = false;
};

MenuListing buildListing(const AppSource &source, domain::SortMode mode, const QString &query = QString());
}
