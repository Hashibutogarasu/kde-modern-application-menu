// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include <QGuiApplication>
#include <QIcon>
#include <QImage>
#include <QQuickView>
#include <QTest>

class CompactIconTest : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase()
    {
        QCoreApplication::addLibraryPath(QStringLiteral(SVG_PLUGIN_DIR));
    }

    void themeIconIsDrawn()
    {
        QIcon::setThemeSearchPaths({QStringLiteral(ICON_DIR)});
        QIcon::setThemeName(QStringLiteral("breeze"));
        QVERIFY(!QIcon::fromTheme(QStringLiteral("start-here-kde-symbolic")).isNull());

        QQuickView view;
        view.setInitialProperties({{QStringLiteral("icon"), QStringLiteral("start-here-kde-symbolic")}});
        view.setSource(QUrl::fromLocalFile(QStringLiteral(UI_DIR "/CompactRepresentation.qml")));
        QVERIFY(view.status() == QQuickView::Ready);
        view.setColor(Qt::transparent);
        view.setResizeMode(QQuickView::SizeViewToRootObject);
        view.show();
        QVERIFY(QTest::qWaitForWindowExposed(&view));
        QVERIFY(view.width() > 0 && view.height() > 0);

        int drawn = 0;
        QTRY_VERIFY_WITH_TIMEOUT((drawn = countOpaquePixels(view.grabWindow())) > 0, 5000);
        QVERIFY2(drawn * 25 >= view.width() * view.height(), qPrintable(QStringLiteral("drawn pixels: %1").arg(drawn)));
    }

private:
    static int countOpaquePixels(const QImage &image)
    {
        int count = 0;
        for (int y = 0; y < image.height(); ++y) {
            for (int x = 0; x < image.width(); ++x) {
                count += qAlpha(image.pixel(x, y)) > 0;
            }
        }
        return count;
    }
};

QTEST_MAIN(CompactIconTest)
#include "tst_compact_icon.moc"
