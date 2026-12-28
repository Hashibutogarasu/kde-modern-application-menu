// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "kconfig_menu_settings.h"

#include "domain/menu_geometry.h"

#include <KConfigGroup>

namespace modernappmenu::infrastructure
{
namespace
{
const QString groupName = QStringLiteral("Menu");
}

KConfigMenuSettings::KConfigMenuSettings(const QString &configFile)
    : m_config(configFile)
{
}

int KConfigMenuSettings::widthPercent() const
{
    m_config.reparseConfiguration();
    return m_config.group(groupName).readEntry("WidthPercent", domain::defaultWidthPercent);
}

domain::SortMode KConfigMenuSettings::sortMode() const
{
    m_config.reparseConfiguration();
    return domain::sortModeFromId(m_config.group(groupName).readEntry("SortMode", QString()));
}

void KConfigMenuSettings::setSortMode(domain::SortMode mode)
{
    m_config.group(groupName).writeEntry("SortMode", domain::sortModeId(mode));
    m_config.sync();
}

int KConfigMenuSettings::hoverBrightness() const
{
    m_config.reparseConfiguration();
    return m_config.group(groupName).readEntry("HoverBrightness", domain::defaultHoverBrightness);
}

void KConfigMenuSettings::setHoverBrightness(int percent)
{
    m_config.group(groupName).writeEntry("HoverBrightness", percent);
    m_config.sync();
}

QString KConfigMenuSettings::primaryColor() const
{
    m_config.reparseConfiguration();
    return m_config.group(groupName).readEntry("PrimaryColor", QString());
}

void KConfigMenuSettings::setPrimaryColor(const QString &color)
{
    m_config.group(groupName).writeEntry("PrimaryColor", color);
    m_config.sync();
}

QString KConfigMenuSettings::secondaryColor() const
{
    m_config.reparseConfiguration();
    return m_config.group(groupName).readEntry("SecondaryColor", QString());
}

void KConfigMenuSettings::setSecondaryColor(const QString &color)
{
    m_config.group(groupName).writeEntry("SecondaryColor", color);
    m_config.sync();
}

int KConfigMenuSettings::animationDuration() const
{
    m_config.reparseConfiguration();
    return m_config.group(groupName).readEntry("AnimationDuration", domain::defaultAnimationDuration);
}

void KConfigMenuSettings::setAnimationDuration(int milliseconds)
{
    m_config.group(groupName).writeEntry("AnimationDuration", milliseconds);
    m_config.sync();
}

domain::BackgroundMode KConfigMenuSettings::backgroundMode() const
{
    m_config.reparseConfiguration();
    return domain::backgroundModeFromId(m_config.group(groupName).readEntry("BackgroundMode", QString()));
}

void KConfigMenuSettings::setBackgroundMode(domain::BackgroundMode mode)
{
    m_config.group(groupName).writeEntry("BackgroundMode", domain::backgroundModeId(mode));
    m_config.sync();
}
}
