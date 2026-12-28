// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>

namespace modernappmenu::domain
{
struct AppEntry {
    QString desktopId;
    QString name;
    QString iconName;
    QString execPath;
};
}
