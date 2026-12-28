// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "domain/app_entry.h"
#include "domain/background_mode.h"
#include "domain/sort_mode.h"

#include <QList>
#include <QString>

namespace modernappmenu::application
{
class AppSource
{
public:
    virtual ~AppSource() = default;
    virtual QList<domain::AppEntry> all() const = 0;
};

class MenuSettings
{
public:
    virtual ~MenuSettings() = default;
    virtual int widthPercent() const = 0;
    virtual domain::SortMode sortMode() const = 0;
    virtual void setSortMode(domain::SortMode mode) = 0;
    virtual int hoverBrightness() const = 0;
    virtual void setHoverBrightness(int percent) = 0;
    virtual QString primaryColor() const = 0;
    virtual void setPrimaryColor(const QString &color) = 0;
    virtual QString secondaryColor() const = 0;
    virtual void setSecondaryColor(const QString &color) = 0;
    virtual int animationDuration() const = 0;
    virtual void setAnimationDuration(int milliseconds) = 0;
    virtual domain::BackgroundMode backgroundMode() const = 0;
    virtual void setBackgroundMode(domain::BackgroundMode mode) = 0;
};
}
