// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "sort_mode.h"

namespace modernappmenu::domain
{
QList<SortMode> allSortModes()
{
    return {SortMode::Alphabetical, SortMode::Gojuon};
}

bool hasIndex(SortMode mode)
{
    switch (mode) {
    case SortMode::Alphabetical:
    case SortMode::Gojuon:
        return true;
    }
    return false;
}

QString sortModeId(SortMode mode)
{
    return mode == SortMode::Gojuon ? QStringLiteral("gojuon") : QStringLiteral("alphabetical");
}

SortMode sortModeFromId(const QString &id)
{
    return id == QLatin1String("gojuon") ? SortMode::Gojuon : SortMode::Alphabetical;
}

QString sortModeLabel(SortMode mode)
{
    return mode == SortMode::Gojuon ? QStringLiteral("50音順") : QStringLiteral("A〜Z");
}
}
