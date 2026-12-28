// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QString>
#include <QStringList>

#include <optional>

namespace modernappmenu::domain
{
class LauncherBinding
{
public:
    LauncherBinding() = default;
    explicit LauncherBinding(QStringList parts);

    static LauncherBinding dbusCall(const QString &service, const QString &path, const QString &interface, const QString &method);

    const QStringList &parts() const;

    bool operator==(const LauncherBinding &other) const = default;

private:
    QStringList m_parts;
};

using Binding = std::optional<LauncherBinding>;
}
