// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "user_profile.h"

#include <KUser>

namespace modernappmenu::infrastructure
{
QString UserProfile::faceIconPath()
{
    return KUser().faceIconPath();
}

QString UserProfile::displayName()
{
    const KUser user;
    const QString fullName = user.property(KUser::FullName).toString();
    return fullName.isEmpty() ? user.loginName() : fullName;
}
}
