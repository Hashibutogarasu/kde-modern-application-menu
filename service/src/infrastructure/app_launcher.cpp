// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "app_launcher.h"

#include <KIO/ApplicationLauncherJob>
#include <KService>

namespace modernappmenu::infrastructure
{
void AppLauncher::launch(const QString &desktopId)
{
    const KService::Ptr service = KService::serviceByStorageId(desktopId);
    if (!service) {
        return;
    }
    auto *job = new KIO::ApplicationLauncherJob(service);
    job->start();
}
}
