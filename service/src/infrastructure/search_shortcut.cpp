// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "search_shortcut.h"

#include <KGlobalAccel>
#include <KLocalizedString>

#include <QDBusConnection>
#include <QDBusMessage>

namespace modernappmenu::infrastructure
{
namespace
{
const QString ownComponent = QStringLiteral("modernappmenu");
const QString ownAction = QStringLiteral("search");
const QString krunnerComponent = QStringLiteral("org.kde.krunner.desktop");
const QString krunnerAction = QStringLiteral("_launch");

void restoreKRunnerShortcut(const QList<QKeySequence> &keys)
{
    QList<int> codes;
    for (const QKeySequence &key : keys) {
        codes.append(key[0].toCombined());
    }
    auto message = QDBusMessage::createMethodCall(QStringLiteral("org.kde.kglobalaccel"),
                                                  QStringLiteral("/kglobalaccel"),
                                                  QStringLiteral("org.kde.KGlobalAccel"),
                                                  QStringLiteral("setForeignShortcut"));
    message << QStringList{krunnerComponent, krunnerAction, QString(), QString()} << QVariant::fromValue(codes);
    QDBusConnection::sessionBus().call(message, QDBus::NoBlock);
}
}

SearchShortcut::SearchShortcut(QObject *parent)
    : QObject(parent)
{
    m_action.setObjectName(ownAction);
    m_action.setText(i18nd("modernappmenu", "Search Applications"));
    m_action.setProperty("componentName", ownComponent);
    m_action.setProperty("componentDisplayName", QStringLiteral("Modern Applications Menu"));

    auto *accel = KGlobalAccel::self();
    m_krunnerKeys = accel->globalShortcut(krunnerComponent, krunnerAction);

    const QList<QKeySequence> stored = accel->globalShortcut(ownComponent, ownAction);
    if (stored.isEmpty() || stored == m_krunnerKeys) {
        for (const QKeySequence &key : std::as_const(m_krunnerKeys)) {
            KGlobalAccel::stealShortcutSystemwide(key);
        }
        m_tookFromKRunner = !m_krunnerKeys.isEmpty();
    }

    accel->setDefaultShortcut(&m_action, m_krunnerKeys, KGlobalAccel::Autoloading);
    accel->setShortcut(&m_action, m_krunnerKeys, KGlobalAccel::Autoloading);

    connect(&m_action, &QAction::triggered, this, &SearchShortcut::activated);
}

SearchShortcut::~SearchShortcut()
{
    KGlobalAccel::self()->removeAllShortcuts(&m_action);
    if (m_tookFromKRunner) {
        restoreKRunnerShortcut(m_krunnerKeys);
    }
}
}
