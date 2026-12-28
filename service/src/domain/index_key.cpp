// SPDX-FileCopyrightText: 2026 Hashibutogarasu
// SPDX-License-Identifier: LGPL-2.1-or-later

#include "index_key.h"

namespace modernappmenu::domain
{
namespace
{
const QString digitsKey = QStringLiteral("#");
const QString otherKey = QStringLiteral("他");

struct KanaRow {
    QString key;
    QString members;
};

const QList<KanaRow> &kanaRows()
{
    static const QList<KanaRow> rows = {
        {QStringLiteral("あ"), QStringLiteral("あいうえおぁぃぅぇぉ")},
        {QStringLiteral("か"), QStringLiteral("かきくけこゕゖ")},
        {QStringLiteral("さ"), QStringLiteral("さしすせそ")},
        {QStringLiteral("た"), QStringLiteral("たちつてとっ")},
        {QStringLiteral("な"), QStringLiteral("なにぬねの")},
        {QStringLiteral("は"), QStringLiteral("はひふへほ")},
        {QStringLiteral("ま"), QStringLiteral("まみむめも")},
        {QStringLiteral("や"), QStringLiteral("やゆよゃゅょ")},
        {QStringLiteral("ら"), QStringLiteral("らりるれろ")},
        {QStringLiteral("わ"), QStringLiteral("わをんゎゐゑ")},
    };
    return rows;
}

QStringList kanaKeys()
{
    QStringList keys;
    for (const KanaRow &row : kanaRows()) {
        keys.append(row.key);
    }
    return keys;
}

QStringList latinKeys()
{
    QStringList keys;
    for (char letter = 'A'; letter <= 'Z'; ++letter) {
        keys.append(QString(QChar::fromLatin1(letter)));
    }
    return keys;
}

QChar toHiragana(QChar c)
{
    if (c.unicode() >= 0x30A1 && c.unicode() <= 0x30F6) {
        return QChar(c.unicode() - 0x60);
    }
    return c;
}
}

QString indexKeyFor(const QString &name)
{
    const QString normalized = name.trimmed().normalized(QString::NormalizationForm_KC);
    if (normalized.isEmpty()) {
        return otherKey;
    }

    const QChar first = toHiragana(normalized.at(0));
    const QChar base = QString(first).normalized(QString::NormalizationForm_D).at(0);

    if (base.unicode() < 0x80) {
        if (base.isLetter()) {
            return QString(base.toUpper());
        }
        if (base.isDigit()) {
            return digitsKey;
        }
        return otherKey;
    }

    for (const KanaRow &row : kanaRows()) {
        if (row.members.contains(base)) {
            return row.key;
        }
    }
    return otherKey;
}

QStringList indexKeyOrder(SortMode mode)
{
    if (mode == SortMode::Gojuon) {
        return kanaKeys() + QStringList{digitsKey} + latinKeys() + QStringList{otherKey};
    }
    return QStringList{digitsKey} + latinKeys() + kanaKeys() + QStringList{otherKey};
}
}
