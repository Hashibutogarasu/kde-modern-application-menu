// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "application/super_key_service.h"
#include "domain/menu_endpoint.h"
#include "fakes.h"

#include <QTest>

using namespace modernappmenu;

class SuperKeyServiceTest : public QObject
{
    Q_OBJECT

private:
    const domain::LauncherBinding own = domain::menuEndpointBinding();
    const domain::LauncherBinding kickoff = domain::LauncherBinding::dbusCall(QStringLiteral("org.kde.plasmashell"),
                                                                              QStringLiteral("/PlasmaShell"),
                                                                              QStringLiteral("org.kde.PlasmaShell"),
                                                                              QStringLiteral("activateLauncherMenu"));

    fakes::InMemoryBindings bindings;
    fakes::InMemoryStore store;
    fakes::CountingReloader reloader;

    application::SuperKeyService makeService()
    {
        return application::SuperKeyService(own, bindings, store, reloader);
    }

private Q_SLOTS:
    void init()
    {
        bindings.value = kickoff;
        store.saved.reset();
        reloader.reloads = 0;
    }

    void engageReplacesLauncherBinding()
    {
        auto service = makeService();
        service.engage();
        QCOMPARE(bindings.value, domain::Binding(own));
        QVERIFY(service.isEngaged());
        QCOMPARE(reloader.reloads, 1);
    }

    void engageTwiceKeepsTheOriginalBinding()
    {
        auto service = makeService();
        service.engage();
        service.engage();
        QCOMPARE(store.saved, std::optional<domain::Binding>(domain::Binding(kickoff)));
        QCOMPARE(reloader.reloads, 1);
    }

    void releaseRestoresLauncherBinding()
    {
        auto service = makeService();
        service.engage();
        service.release();
        QCOMPARE(bindings.value, domain::Binding(kickoff));
        QVERIFY(!service.isEngaged());
        QVERIFY(!store.saved.has_value());
        QCOMPARE(reloader.reloads, 2);
    }

    void releaseRestoresAbsentBinding()
    {
        bindings.value = std::nullopt;
        auto service = makeService();
        service.engage();
        service.release();
        QVERIFY(!bindings.value.has_value());
    }

    void releaseWithoutEngageChangesNothing()
    {
        auto service = makeService();
        service.release();
        QCOMPARE(bindings.value, domain::Binding(kickoff));
        QCOMPARE(reloader.reloads, 0);
    }

    void releaseKeepsBindingChangedByUser()
    {
        auto service = makeService();
        service.engage();
        const domain::LauncherBinding custom(QStringList{QStringLiteral("custom")});
        bindings.value = custom;
        service.release();
        QCOMPARE(bindings.value, domain::Binding(custom));
        QVERIFY(!store.saved.has_value());
    }
};

QTEST_GUILESS_MAIN(SuperKeyServiceTest)
#include "tst_super_key_service.moc"
