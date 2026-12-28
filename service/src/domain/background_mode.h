// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>

namespace modernappmenu::domain
{
enum class BackgroundMode {
    Default,
    Blur,
    Frosted,
};

QString backgroundModeId(BackgroundMode mode);

BackgroundMode backgroundModeFromId(const QString &id);

constexpr int defaultHoverBrightness = 50;
constexpr int defaultAnimationDuration = 220;
}
