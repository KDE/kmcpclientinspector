/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorlogexporter.h"
#include <QDateTime>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QMetaEnum>

using namespace Qt::Literals::StringLiterals;
using McpManager = TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager;

QByteArray KMcpClientInspectorLogExporter::toJson(const QList<McpManager::MessageInfo> &infos)
{
    const QMetaEnum methodEnum = QMetaEnum::fromType<McpManager::MethodType>();
    QJsonArray messages;
    for (const auto &info : infos) {
        QJsonObject obj;
        if (info.identifier >= 0) {
            obj["id"_L1] = info.identifier;
        }
        if (info.elapsedMs >= 0) {
            obj["elapsedMs"_L1] = info.elapsedMs;
        }
        switch (info.direction) {
        case McpManager::MessageDirection::Sent:
            obj["direction"_L1] = u"sent"_s;
            break;
        case McpManager::MessageDirection::Received:
            obj["direction"_L1] = u"received"_s;
            break;
        }
        obj["method"_L1] = QString::fromLatin1(methodEnum.valueToKey(static_cast<int>(info.type)));
        obj["dateTime"_L1] = info.dateTime.toString(Qt::ISODateWithMs);
        obj["message"_L1] = info.message;
        messages.append(obj);
    }

    QJsonObject root;
    root["version"_L1] = 1;
    root["exportedAt"_L1] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    root["messages"_L1] = messages;
    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}

QByteArray KMcpClientInspectorLogExporter::toJson(const QList<KMcpClientInspectorServerLogModel::ServerLogInfo> &infos)
{
    QJsonArray messages;
    for (const auto &info : infos) {
        QJsonObject obj;
        obj["dateTime"_L1] = info.dateTime.toString(Qt::ISODateWithMs);
        obj["message"_L1] = TextAutoGenerateTextMcpProtocolCore::McpProtocolLoggingMessageNotificationParams::toJson(info.params);
        messages.append(obj);
    }

    QJsonObject root;
    root["version"_L1] = 1;
    root["exportedAt"_L1] = QDateTime::currentDateTimeUtc().toString(Qt::ISODateWithMs);
    root["messages"_L1] = messages;
    return QJsonDocument(root).toJson(QJsonDocument::Indented);
}
