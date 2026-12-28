// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "domain/menu_endpoint.h"
#include "infrastructure/config_original_binding_store.h"
#include "infrastructure/kwin_binding_repository.h"

#include <QTemporaryDir>
#include <QTest>

using namespace modernappmenu;

class ConfigAdaptersTest : public QObject
{
    Q_OBJECT

private:
    QTemporaryDir dir;

    QString file(const QString &name) const
    {
        return dir.filePath(name);
    }

private Q_SLOTS:
    void repositoryReportsAbsentKey()
    {
        infrastructure::KWinBindingRepository repository(file(QStringLiteral("absent")));
        QVERIFY(!repository.current().has_value());
    }

    void repositoryRoundTripsBinding()
    {
        const QString path = file(QStringLiteral("kwinrc"));
        infrastructure::KWinBindingRepository writer(path);
        writer.apply(domain::menuEndpointBinding());

        infrastructure::KWinBindingRepository reader(path);
        QCOMPARE(reader.current(), domain::Binding(domain::menuEndpointBinding()));
    }

    void repositoryDeletesKeyForAbsentBinding()
    {
        infrastructure::KWinBindingRepository repository(file(QStringLiteral("delete")));
        repository.apply(domain::menuEndpointBinding());
        repository.apply(std::nullopt);
        QVERIFY(!repository.current().has_value());
    }

    void storeStartsEmpty()
    {
        infrastructure::ConfigOriginalBindingStore store(file(QStringLiteral("empty")));
        QVERIFY(!store.load().has_value());
    }

    void storeKeepsBinding()
    {
        const QString path = file(QStringLiteral("binding"));
        infrastructure::ConfigOriginalBindingStore(path).save(domain::menuEndpointBinding());

        const auto loaded = infrastructure::ConfigOriginalBindingStore(path).load();
        QVERIFY(loaded.has_value());
        QCOMPARE(*loaded, domain::Binding(domain::menuEndpointBinding()));
    }

    void storeKeepsAbsentBinding()
    {
        const QString path = file(QStringLiteral("none"));
        infrastructure::ConfigOriginalBindingStore(path).save(std::nullopt);

        const auto loaded = infrastructure::ConfigOriginalBindingStore(path).load();
        QVERIFY(loaded.has_value());
        QVERIFY(!loaded->has_value());
    }

    void storeClears()
    {
        infrastructure::ConfigOriginalBindingStore store(file(QStringLiteral("clear")));
        store.save(domain::menuEndpointBinding());
        store.clear();
        QVERIFY(!store.load().has_value());
    }
};

QTEST_GUILESS_MAIN(ConfigAdaptersTest)
#include "tst_config_adapters.moc"
