/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include <QString>
class QWidget;

namespace KMcpClientInspectorUtils
{
[[nodiscard]] bool saveToFile(const QString &fileName, const QString &text, QString &errorStr);
[[nodiscard]] QString saveTextAs(const QString &text, const QString &filter, QWidget *parent);
};
