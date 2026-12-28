// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "sort_mode.h"

#include <QStringList>

namespace modernappmenu::domain
{
QString indexKeyFor(const QString &name);

QStringList indexKeyOrder(SortMode mode);
}
