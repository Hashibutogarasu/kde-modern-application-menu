// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "kwin_reloader.h"

#include <QDBusConnection>
#include <QDBusMessage>

namespace modernappmenu::infrastructure
{
void KWinReloader::reload()
{
    const auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.KWin"),
                                                        QStringLiteral("/KWin"),
                                                        QStringLiteral("org.kde.KWin"),
                                                        QStringLiteral("reconfigure"));
    QDBusConnection::sessionBus().call(message, QDBus::NoBlock);
}
}
