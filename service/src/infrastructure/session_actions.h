// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>

namespace modernappmenu::infrastructure
{
class SessionActions
{
public:
    static void shutdown();
    static void logout();
    static void switchUser();

    static QString shutdownTooltip();
    static QString logoutTooltip();
    static QString switchUserTooltip();
};
}
