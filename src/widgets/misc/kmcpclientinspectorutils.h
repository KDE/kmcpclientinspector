/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include <QByteArray>
#include <QString>
class QWidget;

namespace KMcpClientInspectorUtils
{
[[nodiscard]] bool saveToFile(const QString &fileName, const QByteArray &text, QString &errorStr);
[[nodiscard]] QString saveTextAs(const QByteArray &text, const QString &filter, QWidget *parent);
};
