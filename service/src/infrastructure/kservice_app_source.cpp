// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "kservice_app_source.h"

#include <KApplicationTrader>
#include <KShell>

#include <QSet>
#include <QStandardPaths>

namespace modernappmenu::infrastructure
{
namespace
{
QString executablePath(const KService &service)
{
    const QStringList arguments = KShell::splitArgs(service.exec());
    for (const QString &argument : arguments) {
        if (argument == QLatin1String("env") || argument.contains(QLatin1Char('='))) {
            continue;
        }
        const QString resolved = QStandardPaths::findExecutable(argument);
        return resolved.isEmpty() ? argument : resolved;
    }
    return {};
}
}

QList<domain::AppEntry> KServiceAppSource::all() const
{
    const auto services = KApplicationTrader::query([](const KService::Ptr &service) {
        return !service->noDisplay();
    });

    QList<domain::AppEntry> entries;
    QSet<QString> seen;
    for (const KService::Ptr &service : services) {
        if (seen.contains(service->storageId())) {
            continue;
        }
        seen.insert(service->storageId());
        entries.append({service->storageId(), service->name(), service->icon(), executablePath(*service)});
    }
    return entries;
}
}
