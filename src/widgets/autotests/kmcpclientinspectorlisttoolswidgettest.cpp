/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlisttoolswidgettest.h"
#include "actions/kmcpclientinspectorlisttoolswidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QTest>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>
#include <TextAutoGenerateTextMcpProtocolCore/McpServer>
QTEST_MAIN(KMcpClientInspectorListToolsWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorListToolsWidgetTest::KMcpClientInspectorListToolsWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorListToolsWidgetTest::shouldHaveDefaultValues()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorListToolsWidget w(&manager);

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);
    QCOMPARE(mainLayout->indexOf(w.findChild<QPushButton *>(u"actionButton"_s)), 0);

    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(mSummaryLabel);
    QVERIFY(mSummaryLabel->text().isEmpty());
    QVERIFY(mSummaryLabel->isHidden());
    QCOMPARE(mainLayout->indexOf(mSummaryLabel), 1);

    auto mToolsSizeTreeWidget = w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s);
    QVERIFY(mToolsSizeTreeWidget);
    QCOMPARE(mToolsSizeTreeWidget->columnCount(), 3);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItemCount(), 0);
    QVERIFY(mToolsSizeTreeWidget->isHidden());
    QVERIFY(mToolsSizeTreeWidget->isSortingEnabled());
    QCOMPARE(mainLayout->indexOf(mToolsSizeTreeWidget), 2);

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    QVERIFY(mJsonPlainTextEditWidget);
    QCOMPARE(mainLayout->indexOf(mJsonPlainTextEditWidget), 3);
}

void KMcpClientInspectorListToolsWidgetTest::shouldEstimateTokens()
{
    QCOMPARE(KMcpClientInspectorListToolsWidget::estimatedTokens(0), 0);
    QCOMPARE(KMcpClientInspectorListToolsWidget::estimatedTokens(1), 1);
    QCOMPARE(KMcpClientInspectorListToolsWidget::estimatedTokens(4), 1);
    QCOMPARE(KMcpClientInspectorListToolsWidget::estimatedTokens(5), 2);
    QCOMPARE(KMcpClientInspectorListToolsWidget::estimatedTokens(400), 100);

    const QJsonObject tool = QJsonDocument::fromJson(R"({"name": "a"})").object();
    QCOMPARE(KMcpClientInspectorListToolsWidget::toolDefinitionSize(tool), QByteArray(R"({"name":"a"})").size());
}

void KMcpClientInspectorListToolsWidgetTest::shouldShowToolsSize()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorListToolsWidget w(&manager);
    const QJsonObject obj = QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {"tools": [
        {"name": "small", "inputSchema": {"type": "object"}},
        {"name": "big", "description": "A tool with a much longer description to make it bigger", "inputSchema": {"type": "object", "properties": {"path": {"type": "string"}}}}
    ]}})")
                                .object();
    w.setResult(obj);

    auto mToolsSizeTreeWidget = w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s);
    QVERIFY(!mToolsSizeTreeWidget->isHidden());
    QCOMPARE(mToolsSizeTreeWidget->topLevelItemCount(), 2);
    // Sorted by estimated tokens, biggest first
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(0)->text(0), u"big"_s);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(1)->text(0), u"small"_s);

    const QJsonArray tools = obj["result"_L1].toObject()["tools"_L1].toArray();
    const qsizetype smallBytes = KMcpClientInspectorListToolsWidget::toolDefinitionSize(tools.at(0).toObject());
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(1)->data(1, Qt::DisplayRole).toLongLong(), smallBytes);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(1)->data(2, Qt::DisplayRole).toLongLong(), KMcpClientInspectorListToolsWidget::estimatedTokens(smallBytes));

    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(!mSummaryLabel->isHidden());
    QVERIFY(mSummaryLabel->text().startsWith(u"2 tools"_s));

    QCOMPARE(QJsonDocument::fromJson(w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s)->toPlainText().toUtf8()).object(), obj);
}

void KMcpClientInspectorListToolsWidgetTest::shouldHideToolsSizeWithoutTools()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorListToolsWidget w(&manager);
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {"tools": [{"name": "a"}]}})").object());
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 2, "result": {"tools": []}})").object());

    auto mToolsSizeTreeWidget = w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItemCount(), 0);
    QVERIFY(mToolsSizeTreeWidget->isHidden());
    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(mSummaryLabel->isHidden());
    QVERIFY(mSummaryLabel->text().isEmpty());
}

#include "moc_kmcpclientinspectorlisttoolswidgettest.cpp"
