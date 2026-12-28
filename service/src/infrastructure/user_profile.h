// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>

namespace modernappmenu::infrastructure
{
struct UserProfile {
    static QString faceIconPath();
    static QString displayName();
};
}
