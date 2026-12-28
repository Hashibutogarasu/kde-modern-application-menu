// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QList>
#include <QString>

namespace modernappmenu::domain
{
enum class SortMode {
    Alphabetical,
    Gojuon,
};

QList<SortMode> allSortModes();

bool hasIndex(SortMode mode);

QString sortModeId(SortMode mode);

SortMode sortModeFromId(const QString &id);

QString sortModeLabel(SortMode mode);
}
