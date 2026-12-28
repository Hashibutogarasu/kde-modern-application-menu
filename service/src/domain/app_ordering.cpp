// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "app_ordering.h"

#include "index_key.h"

#include <QCollator>

#include <algorithm>

namespace modernappmenu::domain
{
QList<AppEntry> orderApps(QList<AppEntry> entries, SortMode mode)
{
    const QStringList keys = indexKeyOrder(mode);

    QCollator collator;
    collator.setCaseSensitivity(Qt::CaseInsensitive);
    collator.setNumericMode(true);

    std::stable_sort(entries.begin(), entries.end(), [&](const AppEntry &a, const AppEntry &b) {
        const int rankA = keys.indexOf(indexKeyFor(a.name));
        const int rankB = keys.indexOf(indexKeyFor(b.name));
        if (rankA != rankB) {
            return rankA < rankB;
        }
        return collator.compare(a.name, b.name) < 0;
    });
    return entries;
}

QList<IndexSlot> indexSlots(const QList<AppEntry> &ordered)
{
    QList<IndexSlot> slots;
    QString lastKey;
    for (int row = 0; row < ordered.size(); ++row) {
        const QString key = indexKeyFor(ordered.at(row).name);
        if (key != lastKey) {
            slots.append({key, row});
            lastKey = key;
        }
    }
    return slots;
}

int jumpRow(const QList<IndexSlot> &slots, const QStringList &keyOrder, const QString &key)
{
    if (slots.isEmpty()) {
        return -1;
    }
    const int start = keyOrder.indexOf(key);
    if (start < 0) {
        return -1;
    }
    for (int position = start; position < keyOrder.size(); ++position) {
        for (const IndexSlot &slot : slots) {
            if (slot.key == keyOrder.at(position)) {
                return slot.row;
            }
        }
    }
    return slots.last().row;
}
}
