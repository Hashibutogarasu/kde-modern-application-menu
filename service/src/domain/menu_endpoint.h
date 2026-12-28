// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "launcher_binding.h"

namespace modernappmenu::domain
{
inline LauncherBinding menuEndpointBinding()
{
    return LauncherBinding::dbusCall(QStringLiteral("org.kde.kded6"),
                                     QStringLiteral("/modules/modernappmenu"),
                                     QStringLiteral("com.karasu256.modernappmenu"),
                                     QStringLiteral("activate"));
}
}
