// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_window.h"

#include "domain/menu_geometry.h"

#include <KWindowEffects>
#include <LayerShellQt/Shell>
#include <LayerShellQt/Window>

#include <QGuiApplication>
#include <QQmlContext>
#include <QQuickItem>
#include <QScreen>

namespace modernappmenu::presentation
{
MenuWindow::MenuWindow(MenuController &controller, const application::MenuSettings &settings, QObject *parent)
    : QObject(parent)
    , m_controller(controller)
    , m_settings(settings)
{
    connect(&m_controller, &MenuController::dismissRequested, this, &MenuWindow::close);
    connect(&m_controller, &MenuController::panelRectChanged, this, &MenuWindow::applyBlur);
    connect(&m_controller, &MenuController::appearanceChanged, this, &MenuWindow::applyBlur);
}

void MenuWindow::applyBlur()
{
    if (!m_view || !m_view->isVisible()) {
        return;
    }
    const QRect visiblePanel = m_controller.panelRect().intersected(QRect(QPoint(0, 0), m_view->size()));
    const bool blurred = domain::backgroundModeFromId(m_controller.backgroundMode()) != domain::BackgroundMode::Default && !visiblePanel.isEmpty();
    KWindowEffects::enableBlurBehind(m_view.get(), blurred, QRegion(visiblePanel));
}

void MenuWindow::toggle()
{
    if (m_open) {
        close();
    } else {
        open();
    }
}

void MenuWindow::ensureOpen()
{
    if (!m_open) {
        open();
    }
}

bool MenuWindow::isVisible() const
{
    return m_view && m_view->isVisible();
}

void MenuWindow::ensureView()
{
    if (m_view) {
        return;
    }

    const bool wayland = QGuiApplication::platformName() == QLatin1String("wayland");
    if (wayland) {
        LayerShellQt::Shell::useLayerShell();
    }

    m_view = std::make_unique<QQuickView>();
    m_view->setColor(Qt::transparent);
    m_view->setFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);
    m_view->setResizeMode(QQuickView::SizeRootObjectToView);
    m_view->rootContext()->setContextProperty(QStringLiteral("menu"), &m_controller);

    m_controller.setPanelWidth(domain::menuWidth(QGuiApplication::primaryScreen()->geometry().width(), m_settings.widthPercent()));
    m_view->setSource(QUrl(QStringLiteral("qrc:/modernappmenu/MenuView.qml")));

    connect(m_view.get(), &QWindow::activeChanged, this, [this] {
        if (m_view->isActive()) {
            m_activated = true;
        } else if (m_open && m_activated) {
            close();
        }
    });

    if (wayland) {
        m_layer = LayerShellQt::Window::get(m_view.get());
        if (m_layer) {
            m_layer->setScope(QStringLiteral("modernappmenu"));
            m_layer->setLayer(LayerShellQt::Window::LayerOverlay);
            m_layer->setAnchors({LayerShellQt::Window::AnchorLeft, LayerShellQt::Window::AnchorTop, LayerShellQt::Window::AnchorBottom});
            m_layer->setKeyboardInteractivity(LayerShellQt::Window::KeyboardInteractivityOnDemand);
            m_layer->setExclusiveZone(-1);
        }
    }

    if (QQuickItem *root = m_view->rootObject()) {
        connect(root, SIGNAL(closed()), this, SLOT(onClosedByQml()));
        connect(root, SIGNAL(dismissed()), this, SLOT(onDismissed()));
    }
}

void MenuWindow::applyGeometry()
{
    const QRect area = QGuiApplication::primaryScreen()->geometry();
    m_controller.setPanelWidth(domain::menuWidth(area.width(), m_settings.widthPercent()));
    const QSize size(m_controller.panelWidth(), area.height());
    if (m_view->size() == size) {
        return;
    }
    if (m_layer) {
        m_layer->setDesiredSize(QSize(size.width(), 0));
    }
    m_view->resize(size);
}

void MenuWindow::open()
{
    ensureView();
    QQuickItem *root = m_view->rootObject();
    if (!root) {
        return;
    }
    m_controller.setSearchText(QString());
    m_controller.reload();

    applyGeometry();
    QMetaObject::invokeMethod(root, "resetState");

    m_activated = false;
    m_open = true;
    connect(
        m_view.get(),
        &QQuickWindow::frameSwapped,
        this,
        [this, root] {
            if (m_open) {
                root->setProperty("open", true);
            }
        },
        Qt::SingleShotConnection);
    m_view->show();
    m_view->requestActivate();
    applyBlur();
}

void MenuWindow::onDismissed()
{
    close();
}

void MenuWindow::onClosedByQml()
{
    if (m_view && !m_open) {
        m_view->hide();
    }
}

void MenuWindow::close()
{
    if (!m_open) {
        return;
    }
    m_open = false;
    if (m_view) {
        if (QQuickItem *root = m_view->rootObject()) {
            root->setProperty("open", false);
        }
    }
}
}
