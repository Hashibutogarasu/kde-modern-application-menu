// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "background_mode.h"

namespace modernappmenu::domain
{
QString backgroundModeId(BackgroundMode mode)
{
    switch (mode) {
    case BackgroundMode::Blur:
        return QStringLiteral("blur");
    case BackgroundMode::Frosted:
        return QStringLiteral("frosted");
    case BackgroundMode::Default:
        break;
    }
    return QStringLiteral("default");
}

BackgroundMode backgroundModeFromId(const QString &id)
{
    if (id == QLatin1String("blur")) {
        return BackgroundMode::Blur;
    }
    if (id == QLatin1String("frosted")) {
        return BackgroundMode::Frosted;
    }
    return BackgroundMode::Default;
}
}
