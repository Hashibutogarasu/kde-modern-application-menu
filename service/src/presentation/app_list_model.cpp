// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "app_list_model.h"

namespace modernappmenu::presentation
{
AppListModel::AppListModel(QObject *parent)
    : QAbstractListModel(parent)
{
}

void AppListModel::setEntries(QList<domain::AppEntry> entries)
{
    beginResetModel();
    m_entries = std::move(entries);
    endResetModel();
}

domain::AppEntry AppListModel::entryAt(int row) const
{
    return m_entries.value(row);
}

int AppListModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_entries.size();
}

QVariant AppListModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_entries.size()) {
        return {};
    }
    const domain::AppEntry &entry = m_entries.at(index.row());
    switch (role) {
    case NameRole:
        return entry.name;
    case IconRole:
        return entry.iconName;
    case DesktopIdRole:
        return entry.desktopId;
    }
    return {};
}

QHash<int, QByteArray> AppListModel::roleNames() const
{
    return {
        {NameRole, "name"},
        {IconRole, "iconName"},
        {DesktopIdRole, "desktopId"},
    };
}
}
