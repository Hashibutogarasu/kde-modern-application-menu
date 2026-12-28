// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "app_filter.h"

namespace modernappmenu::domain
{
bool matchesQuery(const AppEntry &entry, const QString &query)
{
    const QString needle = query.trimmed();
    if (needle.isEmpty()) {
        return true;
    }
    return entry.name.contains(needle, Qt::CaseInsensitive) //
        || entry.desktopId.contains(needle, Qt::CaseInsensitive) //
        || entry.execPath.contains(needle, Qt::CaseInsensitive);
}

QList<AppEntry> filterApps(const QList<AppEntry> &entries, const QString &query)
{
    QList<AppEntry> result;
    for (const AppEntry &entry : entries) {
        if (matchesQuery(entry, query)) {
            result.append(entry);
        }
    }
    return result;
}
}
