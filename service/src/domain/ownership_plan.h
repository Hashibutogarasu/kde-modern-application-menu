// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "launcher_binding.h"

namespace modernappmenu::domain
{
struct TakeoverPlan {
    bool applyOwn;
    Binding remember;
};

struct ReleasePlan {
    bool restore;
    Binding restoreTo;
};

TakeoverPlan planTakeover(const Binding &current, const LauncherBinding &own);

ReleasePlan planRelease(const Binding &current, const std::optional<Binding> &saved, const LauncherBinding &own);
}
