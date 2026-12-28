// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "domain/app_filter.h"

#include <QTest>

using namespace modernappmenu::domain;

class AppFilterTest : public QObject
{
    Q_OBJECT

private:
    const AppEntry dolphin{QStringLiteral("org.kde.dolphin.desktop"), QStringLiteral("Dolphin"), QStringLiteral("system-file-manager"), QStringLiteral("/usr/bin/dolphin")};

private Q_SLOTS:
    void matchesName_data()
    {
        QTest::addColumn<QString>("query");
        QTest::addColumn<bool>("expected");

        QTest::newRow("name") << QStringLiteral("olphi") << true;
        QTest::newRow("name ignores case") << QStringLiteral("DOLPHIN") << true;
        QTest::newRow("desktop id") << QStringLiteral("org.kde") << true;
        QTest::newRow("executable path") << QStringLiteral("/usr/bin") << true;
        QTest::newRow("executable name") << QStringLiteral("bin/dolph") << true;
        QTest::newRow("empty matches everything") << QString() << true;
        QTest::newRow("blank matches everything") << QStringLiteral("   ") << true;
        QTest::newRow("no match") << QStringLiteral("konsole") << false;
        QTest::newRow("icon name is not searched") << QStringLiteral("file-manager") << false;
    }

    void matchesName()
    {
        QFETCH(QString, query);
        QFETCH(bool, expected);
        QCOMPARE(matchesQuery(dolphin, query), expected);
    }

    void filterKeepsOnlyMatches()
    {
        const AppEntry konsole{QStringLiteral("org.kde.konsole.desktop"), QStringLiteral("Konsole"), QString(), QStringLiteral("/usr/bin/konsole")};
        const auto result = filterApps({dolphin, konsole}, QStringLiteral("konsole"));
        QCOMPARE(result.size(), 1);
        QCOMPARE(result.first().name, QStringLiteral("Konsole"));
    }
};

QTEST_GUILESS_MAIN(AppFilterTest)
#include "tst_app_filter.moc"
