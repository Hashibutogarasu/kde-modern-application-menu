// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#pragma once

#include <QAction>
#include <QKeySequence>
#include <QObject>

namespace modernappmenu::infrastructure
{
class SearchShortcut : public QObject
{
    Q_OBJECT

public:
    explicit SearchShortcut(QObject *parent = nullptr);
    ~SearchShortcut() override;

Q_SIGNALS:
    void activated();

private:
    QAction m_action;
    QList<QKeySequence> m_krunnerKeys;
    bool m_tookFromKRunner = false;
};
}
