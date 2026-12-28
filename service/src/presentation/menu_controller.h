// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "app_list_model.h"
#include "application/menu_listing.h"

#include <QObject>
#include <QRect>

namespace modernappmenu::presentation
{
class MenuController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QObject *apps READ apps CONSTANT)
    Q_PROPERTY(QStringList sortModeLabels READ sortModeLabels CONSTANT)
    Q_PROPERTY(int sortModeIndex READ sortModeIndex WRITE setSortModeIndex NOTIFY listingChanged)
    Q_PROPERTY(bool hasIndex READ hasIndex NOTIFY listingChanged)
    Q_PROPERTY(QStringList indexKeys READ indexKeys NOTIFY listingChanged)
    Q_PROPERTY(int panelWidth READ panelWidth NOTIFY panelWidthChanged)
    Q_PROPERTY(QString searchText READ searchText WRITE setSearchText NOTIFY searchTextChanged)
    Q_PROPERTY(int hoverBrightness READ hoverBrightness NOTIFY appearanceChanged)
    Q_PROPERTY(QString backgroundMode READ backgroundMode NOTIFY appearanceChanged)
    Q_PROPERTY(int animationDuration READ animationDuration NOTIFY appearanceChanged)
    Q_PROPERTY(QString primaryColor READ primaryColor NOTIFY appearanceChanged)
    Q_PROPERTY(QString secondaryColor READ secondaryColor NOTIFY appearanceChanged)
    Q_PROPERTY(QString userIconPath READ userIconPath CONSTANT)
    Q_PROPERTY(QString userName READ userName CONSTANT)
    Q_PROPERTY(QString shutdownTooltip READ shutdownTooltip CONSTANT)
    Q_PROPERTY(QString logoutTooltip READ logoutTooltip CONSTANT)
    Q_PROPERTY(QString switchUserTooltip READ switchUserTooltip CONSTANT)

public:
    MenuController(const application::AppSource &source, application::MenuSettings &settings, QObject *parent = nullptr);

    QObject *apps();
    QStringList sortModeLabels() const;
    int sortModeIndex() const;
    void setSortModeIndex(int index);
    bool hasIndex() const;
    QStringList indexKeys() const;
    int panelWidth() const;
    void setPanelWidth(int width);
    QString searchText() const;
    void setSearchText(const QString &text);
    void requestSearchFocus();
    int hoverBrightness() const;
    QString backgroundMode() const;
    int animationDuration() const;
    QString primaryColor() const;
    QString secondaryColor() const;
    QRect panelRect() const;
    void configureAppearance(int hoverBrightness, const QString &backgroundMode, int animationDuration, const QString &primaryColor, const QString &secondaryColor);
    QString userIconPath() const;
    QString userName() const;
    QString shutdownTooltip() const;
    QString logoutTooltip() const;
    QString switchUserTooltip() const;

    void reload();

    Q_INVOKABLE int jumpRow(const QString &key) const;
    Q_INVOKABLE QString keyForRow(int row) const;
    Q_INVOKABLE void reportPanelGeometry(int x, int y, int width, int height);
    Q_INVOKABLE void launch(int row);
    Q_INVOKABLE void shutdown();
    Q_INVOKABLE void logout();
    Q_INVOKABLE void switchUser();

Q_SIGNALS:
    void listingChanged();
    void panelWidthChanged();
    void appearanceChanged();
    void searchTextChanged();
    void focusSearchRequested();
    void panelRectChanged();
    void dismissRequested();

private:
    const application::AppSource &m_source;
    application::MenuSettings &m_settings;
    AppListModel m_model;
    application::MenuListing m_listing;
    int m_panelWidth = 0;
    QRect m_panelRect;
    QString m_searchText;
};
}
