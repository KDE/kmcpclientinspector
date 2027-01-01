/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlogexportertest.h"
#include "kmcpclientinspectorlogexporter.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTest>
QTEST_GUILESS_MAIN(KMcpClientInspectorLogExporterTest)

using namespace Qt::Literals::StringLiterals;
using McpManager = TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager;

namespace
{
[[nodiscard]] QJsonObject parse(const QByteArray &data)
{
    QJsonParseError error;
    const QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    if (error.error != QJsonParseError::NoError || !doc.isObject()) {
        qWarning() << "Invalid JSON:" << error.errorString();
        return {};
    }
    return doc.object();
}
}

KMcpClientInspectorLogExporterTest::KMcpClientInspectorLogExporterTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorLogExporterTest::shouldExportEmptyList()
{
    const QJsonObject root = parse(KMcpClientInspectorLogExporter::toJson(QList<McpManager::MessageInfo>{}));
    QVERIFY(!root.isEmpty());
    QCOMPARE(root["version"_L1].toInt(), 1);
    QVERIFY(root["messages"_L1].isArray());
    QVERIFY(root["messages"_L1].toArray().isEmpty());

    const QDateTime exportedAt = QDateTime::fromString(root["exportedAt"_L1].toString(), Qt::ISODateWithMs);
    QVERIFY(exportedAt.isValid());
    QCOMPARE(exportedAt.timeSpec(), Qt::UTC);
}

void KMcpClientInspectorLogExporterTest::shouldExportRequest()
{
    McpManager::MessageInfo info;
    info.message = QJsonObject{{u"jsonrpc"_s, u"2.0"_s}, {u"id"_s, 3}, {u"method"_s, u"tools/call"_s}};
    info.dateTime = QDateTime(QDate(2026, 1, 2), QTime(10, 20, 30, 456), QTimeZone::UTC);
    info.identifier = 3;
    // Identifier and type must not be confused: CallTool != enum value 3
    info.type = McpManager::MethodType::CallTool;
    info.direction = McpManager::MessageDirection::Received;
    info.elapsedMs = 12;

    const QJsonObject root = parse(KMcpClientInspectorLogExporter::toJson({info}));
    const QJsonArray messages = root["messages"_L1].toArray();
    QCOMPARE(messages.count(), 1);

    const QJsonObject obj = messages.at(0).toObject();
    QCOMPARE(obj["id"_L1].toInteger(), 3);
    QCOMPARE(obj["elapsedMs"_L1].toInteger(), 12);
    QCOMPARE(obj["direction"_L1].toString(), u"received"_s);
    QCOMPARE(obj["method"_L1].toString(), u"CallTool"_s);
    QCOMPARE(obj["dateTime"_L1].toString(), u"2026-01-02T10:20:30.456Z"_s);
    QCOMPARE(obj["message"_L1].toObject(), info.message);
}

void KMcpClientInspectorLogExporterTest::shouldOmitIdAndElapsedForNotification()
{
    McpManager::MessageInfo info;
    info.message = QJsonObject{{u"jsonrpc"_s, u"2.0"_s}, {u"method"_s, u"notifications/initialized"_s}};
    info.dateTime = QDateTime(QDate(2026, 1, 2), QTime(10, 0), QTimeZone::UTC);
    info.type = McpManager::MethodType::ServerNotification;
    info.direction = McpManager::MessageDirection::Sent;

    const QJsonObject obj = parse(KMcpClientInspectorLogExporter::toJson({info}))["messages"_L1].toArray().at(0).toObject();
    QVERIFY(!obj.contains("id"_L1));
    QVERIFY(!obj.contains("elapsedMs"_L1));
    QCOMPARE(obj["direction"_L1].toString(), u"sent"_s);
    QCOMPARE(obj["method"_L1].toString(), u"ServerNotification"_s);
}

void KMcpClientInspectorLogExporterTest::shouldKeepOrder()
{
    QList<McpManager::MessageInfo> infos;
    for (int i = 1; i <= 3; ++i) {
        McpManager::MessageInfo info;
        info.identifier = i;
        info.type = McpManager::MethodType::Ping;
        infos.append(info);
    }
    const QJsonArray messages = parse(KMcpClientInspectorLogExporter::toJson(infos))["messages"_L1].toArray();
    QCOMPARE(messages.count(), 3);
    for (int i = 0; i < 3; ++i) {
        QCOMPARE(messages.at(i).toObject()["id"_L1].toInteger(), i + 1);
    }
}

#include "moc_kmcpclientinspectorlogexportertest.cpp"
