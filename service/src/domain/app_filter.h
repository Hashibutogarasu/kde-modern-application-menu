// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "app_entry.h"

#include <QList>

namespace modernappmenu::domain
{
bool matchesQuery(const AppEntry &entry, const QString &query);

QList<AppEntry> filterApps(const QList<AppEntry> &entries, const QString &query);
}
