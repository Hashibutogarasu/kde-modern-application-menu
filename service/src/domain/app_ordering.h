// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "app_entry.h"
#include "sort_mode.h"

#include <QList>
#include <QStringList>

namespace modernappmenu::domain
{
struct IndexSlot {
    QString key;
    int row;
};

QList<AppEntry> orderApps(QList<AppEntry> entries, SortMode mode);

QList<IndexSlot> indexSlots(const QList<AppEntry> &ordered);

int jumpRow(const QList<IndexSlot> &slots, const QStringList &keyOrder, const QString &key);
}
