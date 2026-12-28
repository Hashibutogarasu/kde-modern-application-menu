// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "launcher_binding.h"

namespace modernappmenu::domain
{
LauncherBinding::LauncherBinding(QStringList parts)
    : m_parts(std::move(parts))
{
}

LauncherBinding LauncherBinding::dbusCall(const QString &service, const QString &path, const QString &interface, const QString &method)
{
    return LauncherBinding({service, path, interface, method});
}

const QStringList &LauncherBinding::parts() const
{
    return m_parts;
}
}
