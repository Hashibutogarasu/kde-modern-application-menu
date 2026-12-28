// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "application/menu_ports.h"

#include <KConfig>

namespace modernappmenu::infrastructure
{
class KConfigMenuSettings : public application::MenuSettings
{
public:
    explicit KConfigMenuSettings(const QString &configFile = QStringLiteral("modernappmenurc"));

    int widthPercent() const override;
    domain::SortMode sortMode() const override;
    void setSortMode(domain::SortMode mode) override;
    int hoverBrightness() const override;
    void setHoverBrightness(int percent) override;
    QString primaryColor() const override;
    void setPrimaryColor(const QString &color) override;
    QString secondaryColor() const override;
    void setSecondaryColor(const QString &color) override;
    int animationDuration() const override;
    void setAnimationDuration(int milliseconds) override;
    domain::BackgroundMode backgroundMode() const override;
    void setBackgroundMode(domain::BackgroundMode mode) override;

private:
    mutable KConfig m_config;
};
}
