// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "menu_controller.h"

#include "domain/index_key.h"
#include "infrastructure/app_launcher.h"
#include "infrastructure/session_actions.h"
#include "infrastructure/user_profile.h"

#include <KLocalizedString>

#include <QColor>

#include <algorithm>

namespace modernappmenu::presentation
{
using infrastructure::SessionActions;

MenuController::MenuController(const application::AppSource &source, application::MenuSettings &settings, QObject *parent)
    : QObject(parent)
    , m_source(source)
    , m_settings(settings)
    , m_model(this)
{
    reload();
}

QObject *MenuController::apps()
{
    return &m_model;
}

QStringList MenuController::sortModeLabels() const
{
    QStringList labels;
    for (const domain::SortMode mode : domain::allSortModes()) {
        labels.append(mode == domain::SortMode::Gojuon ? i18nd("modernappmenu", "Japanese syllabary order") : i18nd("modernappmenu", "A to Z"));
    }
    return labels;
}

int MenuController::sortModeIndex() const
{
    return domain::allSortModes().indexOf(m_settings.sortMode());
}

void MenuController::setSortModeIndex(int index)
{
    const auto modes = domain::allSortModes();
    if (index < 0 || index >= modes.size() || modes.at(index) == m_settings.sortMode()) {
        return;
    }
    m_settings.setSortMode(modes.at(index));
    reload();
}

bool MenuController::hasIndex() const
{
    return m_listing.hasIndex;
}

QStringList MenuController::indexKeys() const
{
    return m_listing.indexKeys;
}

int MenuController::panelWidth() const
{
    return m_panelWidth;
}

void MenuController::setPanelWidth(int width)
{
    if (m_panelWidth == width) {
        return;
    }
    m_panelWidth = width;
    Q_EMIT panelWidthChanged();
}

QString MenuController::searchText() const
{
    return m_searchText;
}

void MenuController::setSearchText(const QString &text)
{
    if (m_searchText == text) {
        return;
    }
    m_searchText = text;
    Q_EMIT searchTextChanged();
    reload();
}

void MenuController::requestSearchFocus()
{
    Q_EMIT focusSearchRequested();
}

int MenuController::hoverBrightness() const
{
    return m_settings.hoverBrightness();
}

QString MenuController::backgroundMode() const
{
    return domain::backgroundModeId(m_settings.backgroundMode());
}

QRect MenuController::panelRect() const
{
    return m_panelRect;
}

int MenuController::animationDuration() const
{
    return m_settings.animationDuration();
}

QString MenuController::primaryColor() const
{
    return m_settings.primaryColor();
}

QString MenuController::secondaryColor() const
{
    return m_settings.secondaryColor();
}

namespace
{
QString normalizedColor(const QString &text)
{
    if (text.isEmpty() || text == QLatin1String("theme")) {
        return {};
    }
    const QColor parsed(text.startsWith(QLatin1Char('#')) ? text : QLatin1Char('#') + text);
    return parsed.isValid() ? parsed.name(QColor::HexArgb) : QString();
}
}

void MenuController::configureAppearance(int hoverBrightness,
                                         const QString &backgroundMode,
                                         int animationDuration,
                                         const QString &primaryColor,
                                         const QString &secondaryColor)
{
    m_settings.setPrimaryColor(normalizedColor(primaryColor));
    m_settings.setSecondaryColor(normalizedColor(secondaryColor));
    m_settings.setHoverBrightness(std::clamp(hoverBrightness, 0, 100));
    m_settings.setBackgroundMode(domain::backgroundModeFromId(backgroundMode));
    m_settings.setAnimationDuration(std::clamp(animationDuration, 0, 2000));
    Q_EMIT appearanceChanged();
}

void MenuController::reportPanelGeometry(int x, int y, int width, int height)
{
    const QRect rect(x, y, width, height);
    if (m_panelRect == rect) {
        return;
    }
    m_panelRect = rect;
    Q_EMIT panelRectChanged();
}

QString MenuController::userIconPath() const
{
    return infrastructure::UserProfile::faceIconPath();
}

QString MenuController::userName() const
{
    return infrastructure::UserProfile::displayName();
}

QString MenuController::shutdownTooltip() const
{
    return SessionActions::shutdownTooltip();
}

QString MenuController::logoutTooltip() const
{
    return SessionActions::logoutTooltip();
}

QString MenuController::switchUserTooltip() const
{
    return SessionActions::switchUserTooltip();
}

void MenuController::reload()
{
    m_listing = application::buildListing(m_source, m_settings.sortMode(), m_searchText);
    m_model.setEntries(m_listing.entries);
    Q_EMIT listingChanged();
}

int MenuController::jumpRow(const QString &key) const
{
    return domain::jumpRow(m_listing.slots, m_listing.indexKeys, key);
}

QString MenuController::keyForRow(int row) const
{
    return domain::indexKeyFor(m_model.entryAt(row).name);
}

void MenuController::launch(int row)
{
    infrastructure::AppLauncher::launch(m_model.entryAt(row).desktopId);
    Q_EMIT dismissRequested();
}

void MenuController::shutdown()
{
    SessionActions::shutdown();
    Q_EMIT dismissRequested();
}

void MenuController::logout()
{
    SessionActions::logout();
    Q_EMIT dismissRequested();
}

void MenuController::switchUser()
{
    SessionActions::switchUser();
    Q_EMIT dismissRequested();
}
}
