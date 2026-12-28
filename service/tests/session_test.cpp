// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "domain/menu_endpoint.h"
#include "infrastructure/kwin_binding_repository.h"

#include <QTest>

using namespace modernappmenu;

class SessionTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void superKeyPointsToModernAppMenu()
    {
        infrastructure::KWinBindingRepository repository;
        QCOMPARE(repository.current(), domain::Binding(domain::menuEndpointBinding()));
    }

    void superKeyIsBackToTheKdeLauncher()
    {
        infrastructure::KWinBindingRepository repository;
        const auto current = repository.current();
        QVERIFY(current != domain::Binding(domain::menuEndpointBinding()));
        if (current) {
            QCOMPARE(current->parts().at(0), QStringLiteral("org.kde.plasmashell"));
        }
    }
};

QTEST_GUILESS_MAIN(SessionTest)
#include "session_test.moc"
