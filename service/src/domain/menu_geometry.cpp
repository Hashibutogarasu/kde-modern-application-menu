// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_geometry.h"

#include <algorithm>

namespace modernappmenu::domain
{
int menuWidth(int screenWidth, int widthPercent)
{
    const int percent = std::clamp(widthPercent, 10, 100);
    return screenWidth * percent / 100;
}
}
