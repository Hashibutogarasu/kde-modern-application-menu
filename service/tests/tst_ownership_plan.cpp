// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "domain/menu_endpoint.h"
#include "domain/ownership_plan.h"

#include <QTest>

using namespace modernappmenu::domain;

class OwnershipPlanTest : public QObject
{
    Q_OBJECT

private:
    const LauncherBinding own = menuEndpointBinding();
    const LauncherBinding kickoff = LauncherBinding::dbusCall(QStringLiteral("org.kde.plasmashell"),
                                                              QStringLiteral("/PlasmaShell"),
                                                              QStringLiteral("org.kde.PlasmaShell"),
                                                              QStringLiteral("activateLauncherMenu"));

private Q_SLOTS:
    void endpointTargetsKdedModule()
    {
        QCOMPARE(own.parts().size(), 4);
        QCOMPARE(own.parts().at(0), QStringLiteral("org.kde.kded6"));
        QCOMPARE(own.parts().at(1), QStringLiteral("/modules/modernappmenu"));
    }

    void takeoverRemembersCurrentBinding()
    {
        const auto plan = planTakeover(kickoff, own);
        QVERIFY(plan.applyOwn);
        QCOMPARE(plan.remember, Binding(kickoff));
    }

    void takeoverRemembersAbsentBinding()
    {
        const auto plan = planTakeover(std::nullopt, own);
        QVERIFY(plan.applyOwn);
        QVERIFY(!plan.remember.has_value());
    }

    void takeoverIsNoopWhenAlreadyOwned()
    {
        QVERIFY(!planTakeover(own, own).applyOwn);
    }

    void releaseRestoresSavedBinding()
    {
        const auto plan = planRelease(own, std::optional<Binding>(Binding(kickoff)), own);
        QVERIFY(plan.restore);
        QCOMPARE(plan.restoreTo, Binding(kickoff));
    }

    void releaseFallsBackToDefaultWithoutSavedBinding()
    {
        const auto plan = planRelease(own, std::nullopt, own);
        QVERIFY(plan.restore);
        QVERIFY(!plan.restoreTo.has_value());
    }

    void releaseKeepsBindingChangedByUser()
    {
        QVERIFY(!planRelease(kickoff, std::optional<Binding>(Binding(kickoff)), own).restore);
    }
};

QTEST_GUILESS_MAIN(OwnershipPlanTest)
#include "tst_ownership_plan.moc"
