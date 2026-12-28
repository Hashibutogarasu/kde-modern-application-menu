// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "ownership_plan.h"

namespace modernappmenu::domain
{
TakeoverPlan planTakeover(const Binding &current, const LauncherBinding &own)
{
    if (current == own) {
        return {false, std::nullopt};
    }
    return {true, current};
}

ReleasePlan planRelease(const Binding &current, const std::optional<Binding> &saved, const LauncherBinding &own)
{
    if (current != own) {
        return {false, std::nullopt};
    }
    if (saved) {
        return {true, *saved};
    }
    return {true, std::nullopt};
}
}
