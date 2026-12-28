// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "session_actions.h"

#include <KLocalizedString>

#include <QDBusConnection>
#include <QDBusMessage>

namespace modernappmenu::infrastructure
{
namespace
{
const char *const kickerDomain = "plasma_applet_org.kde.plasma.kicker";

void callLogoutPrompt(const QString &method)
{
    const auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.LogoutPrompt"),
                                                        QStringLiteral("/LogoutPrompt"),
                                                        QStringLiteral("org.kde.LogoutPrompt"),
                                                        method);
    QDBusConnection::sessionBus().call(message, QDBus::NoBlock);
}
}

void SessionActions::shutdown()
{
    callLogoutPrompt(QStringLiteral("promptShutDown"));
}

void SessionActions::logout()
{
    callLogoutPrompt(QStringLiteral("promptLogout"));
}

void SessionActions::switchUser()
{
    const auto message = QDBusMessage::createMethodCall(QStringLiteral("org.freedesktop.DisplayManager"),
                                                        qEnvironmentVariable("XDG_SEAT_PATH"),
                                                        QStringLiteral("org.freedesktop.DisplayManager.Seat"),
                                                        QStringLiteral("SwitchToGreeter"));
    QDBusConnection::systemBus().call(message, QDBus::NoBlock);
}

QString SessionActions::shutdownTooltip()
{
    return i18nd(kickerDomain, "Shut Down");
}

QString SessionActions::logoutTooltip()
{
    return i18nd(kickerDomain, "Log Out");
}

QString SessionActions::switchUserTooltip()
{
    return i18nd(kickerDomain, "Switch User");
}
}
