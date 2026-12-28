// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include "domain/app_entry.h"

#include <QAbstractListModel>

namespace modernappmenu::presentation
{
class AppListModel : public QAbstractListModel
{
    Q_OBJECT

public:
    enum Role {
        NameRole = Qt::UserRole + 1,
        IconRole,
        DesktopIdRole,
    };

    explicit AppListModel(QObject *parent = nullptr);

    void setEntries(QList<domain::AppEntry> entries);
    domain::AppEntry entryAt(int row) const;

    int rowCount(const QModelIndex &parent = {}) const override;
    QVariant data(const QModelIndex &index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    QList<domain::AppEntry> m_entries;
};
}
