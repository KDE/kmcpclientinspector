/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include "kmcpclientinspectorserverlogmodel.h"
#include "libkmcpclientinspectorcore_export.h"
#include <QByteArray>
#include <QList>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>

namespace KMcpClientInspectorLogExporter
{
[[nodiscard]] LIBKMCPCLIENTINSPECTORCORE_EXPORT QByteArray
toJson(const QList<TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MessageInfo> &infos);

[[nodiscard]] LIBKMCPCLIENTINSPECTORCORE_EXPORT QByteArray toJson(const QList<KMcpClientInspectorServerLogModel::ServerLogInfo> &infos);
}
