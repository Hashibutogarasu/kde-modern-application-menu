// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "presentation/menu_controller.h"

#include <QGuiApplication>
#include <QQmlContext>
#include <QQuickItem>
#include <QQuickView>
#include <QSignalSpy>
#include <QTest>

using namespace modernappmenu;

namespace
{
class FixedSource : public application::AppSource
{
public:
    QList<domain::AppEntry> all() const override
    {
        return {
            {QStringLiteral("b.desktop"), QStringLiteral("Bravo"), QStringLiteral("bravo"), QStringLiteral("/usr/bin/bravo")},
            {QStringLiteral("a.desktop"), QStringLiteral("Alpha"), QStringLiteral("alpha"), QStringLiteral("/usr/bin/alpha")},
        };
    }
};

class ManySource : public application::AppSource
{
public:
    QList<domain::AppEntry> all() const override
    {
        QList<domain::AppEntry> entries;
        for (int i = 0; i < 15; ++i) {
            const QString name = QStringLiteral("App%1").arg(i, 2, 10, QLatin1Char('0'));
            entries.append({name + QStringLiteral(".desktop"), name, name.toLower(), QStringLiteral("/usr/bin/") + name.toLower()});
        }
        return entries;
    }
};

class MemorySettings : public application::MenuSettings
{
public:
    int widthPercent() const override
    {
        return 30;
    }
    domain::SortMode sortMode() const override
    {
        return m_sortMode;
    }
    void setSortMode(domain::SortMode mode) override
    {
        m_sortMode = mode;
    }
    int hoverBrightness() const override
    {
        return m_hover;
    }
    void setHoverBrightness(int percent) override
    {
        m_hover = percent;
    }
    QString primaryColor() const override
    {
        return m_primary;
    }
    void setPrimaryColor(const QString &color) override
    {
        m_primary = color;
    }
    QString secondaryColor() const override
    {
        return m_secondary;
    }
    void setSecondaryColor(const QString &color) override
    {
        m_secondary = color;
    }
    int animationDuration() const override
    {
        return m_duration;
    }
    void setAnimationDuration(int milliseconds) override
    {
        m_duration = milliseconds;
    }
    domain::BackgroundMode backgroundMode() const override
    {
        return m_mode;
    }
    void setBackgroundMode(domain::BackgroundMode mode) override
    {
        m_mode = mode;
    }

private:
    domain::SortMode m_sortMode = domain::SortMode::Alphabetical;
    int m_hover = 50;
    QString m_primary;
    QString m_secondary;
    int m_duration = 220;
    domain::BackgroundMode m_mode = domain::BackgroundMode::Default;
};
}

class MenuQmlTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void menuViewLoadsWithoutErrors()
    {
        FixedSource source;
        MemorySettings settings;
        presentation::MenuController controller(source, settings);
        controller.setPanelWidth(400);

        QQuickView view;
        view.rootContext()->setContextProperty(QStringLiteral("menu"), &controller);
        view.resize(1280, 800);
        view.setSource(QUrl::fromLocalFile(QStringLiteral(QML_DIR "/MenuView.qml")));

        QStringList errors;
        for (const auto &error : view.errors()) {
            errors.append(error.toString());
        }
        QVERIFY2(view.status() == QQuickView::Ready, qPrintable(errors.join(QLatin1Char('\n'))));
        QVERIFY(view.rootObject() != nullptr);
    }

    void scrollFollowsTheKeyboardSelection()
    {
        ManySource source;
        MemorySettings settings;
        presentation::MenuController controller(source, settings);
        controller.setPanelWidth(400);

        QQuickView view;
        view.rootContext()->setContextProperty(QStringLiteral("menu"), &controller);
        view.setSource(QUrl::fromLocalFile(QStringLiteral(QML_DIR "/MenuView.qml")));
        QVERIFY(view.status() == QQuickView::Ready);
        view.setResizeMode(QQuickView::SizeRootObjectToView);
        view.resize(1280, 800);
        view.show();
        QVERIFY(QTest::qWaitForWindowExposed(&view));
        QMetaObject::invokeMethod(view.rootObject(), "resetState");
        view.rootObject()->setProperty("open", true);
        QTest::qWait(600);

        auto *appList = view.rootObject()->findChild<QObject *>(QStringLiteral("appList"));
        QVERIFY(appList != nullptr);

        for (int i = 0; i < 3; ++i) {
            QTest::keyClick(&view, Qt::Key_Tab);
        }
        QVERIFY(!appList->property("listFocused").toBool());

        for (int i = 0; i < 15; ++i) {
            QTest::keyClick(&view, Qt::Key_Down);
            QCOMPARE(appList->property("selectedIndex").toInt(), i);
            QTRY_VERIFY(appList->property("currentItemVisible").toBool());
        }
    }

    void escapeClearsTheSearchWithoutClosingTheDrawer()
    {
        ManySource source;
        MemorySettings settings;
        presentation::MenuController controller(source, settings);
        controller.setPanelWidth(400);

        QQuickView view;
        view.rootContext()->setContextProperty(QStringLiteral("menu"), &controller);
        view.setSource(QUrl::fromLocalFile(QStringLiteral(QML_DIR "/MenuView.qml")));
        QVERIFY(view.status() == QQuickView::Ready);
        view.setResizeMode(QQuickView::SizeRootObjectToView);
        view.resize(1280, 800);
        view.show();
        QVERIFY(QTest::qWaitForWindowExposed(&view));
        view.rootObject()->setProperty("open", true);
        QTest::qWait(600);

        QSignalSpy dismissed(view.rootObject(), SIGNAL(dismissed()));
        controller.requestSearchFocus();
        controller.setSearchText(QStringLiteral("app"));
        QTest::qWait(100);
        QTest::keyClick(&view, Qt::Key_Escape);
        QTRY_COMPARE(controller.searchText(), QString());
        QCOMPARE(dismissed.count(), 0);
    }

    void rightClickingAnAppLoadsTheKdeActions()
    {
        FixedSource source;
        MemorySettings settings;
        presentation::MenuController controller(source, settings);
        controller.setPanelWidth(400);

        QQuickView view;
        view.rootContext()->setContextProperty(QStringLiteral("menu"), &controller);
        view.resize(1280, 800);
        view.setSource(QUrl::fromLocalFile(QStringLiteral(QML_DIR "/MenuView.qml")));
        QVERIFY(view.status() == QQuickView::Ready);
        view.setResizeMode(QQuickView::SizeRootObjectToView);
        view.resize(1280, 800);
        view.show();
        QVERIFY(QTest::qWaitForWindowExposed(&view));

        view.rootObject()->setProperty("open", true);
        QTest::qWait(600);

        auto *actionMenu = view.rootObject()->findChild<QObject *>(QStringLiteral("actionMenu"));
        QVERIFY(actionMenu != nullptr);
        QTRY_VERIFY(actionMenu->property("appCount").toInt() > 0);
        QCOMPARE(actionMenu->property("actionCount").toInt(), 0);

        QTest::mouseClick(&view, Qt::RightButton, Qt::NoModifier, QPoint(100, 104));
        QTRY_VERIFY(actionMenu->property("actionCount").toInt() > 0);
        QTRY_VERIFY(actionMenu->property("shown").toBool());
    }
};

QTEST_MAIN(MenuQmlTest)
#include "tst_menu_qml.moc"
