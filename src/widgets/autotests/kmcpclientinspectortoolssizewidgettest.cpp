/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectortoolssizewidgettest.h"
#include "actions/kmcpclientinspectortoolssizewidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QSplitter>
#include <QTest>
#include <QTreeWidget>
#include <QVBoxLayout>
QTEST_MAIN(KMcpClientInspectorToolsSizeWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorToolsSizeWidgetTest::KMcpClientInspectorToolsSizeWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldHaveDefaultValues()
{
    KMcpClientInspectorToolsSizeWidget w;

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);
    QCOMPARE(mainLayout->contentsMargins(), QMargins());

    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(mSummaryLabel);
    QVERIFY(mSummaryLabel->text().isEmpty());
    QVERIFY(mSummaryLabel->wordWrap());
    QVERIFY(!mSummaryLabel->toolTip().isEmpty());
    QVERIFY(mSummaryLabel->isHidden());
    QCOMPARE(mainLayout->indexOf(mSummaryLabel), 0);

    auto mToolsSizeTreeWidget = w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s);
    QVERIFY(mToolsSizeTreeWidget);
    QCOMPARE(mToolsSizeTreeWidget->columnCount(), 3);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItemCount(), 0);
    QVERIFY(!mToolsSizeTreeWidget->rootIsDecorated());
    QVERIFY(mToolsSizeTreeWidget->isSortingEnabled());
    QVERIFY(mToolsSizeTreeWidget->isHidden());

    auto splitter = w.findChild<QSplitter *>(u"splitter"_s);
    QVERIFY(splitter);
    QVERIFY(!splitter->childrenCollapsible());
    QCOMPARE(splitter->orientation(), Qt::Horizontal);
    QCOMPARE(splitter->widget(0), mToolsSizeTreeWidget);

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    QVERIFY(mJsonPlainTextEditWidget);
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldEstimateTokens()
{
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::estimatedTokens(0), 0);
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::estimatedTokens(1), 1);
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::estimatedTokens(4), 1);
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::estimatedTokens(5), 2);
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::estimatedTokens(400), 100);
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldComputeToolDefinitionSize()
{
    // Size is the compact JSON size, whitespace in the original response does not count
    const QJsonObject tool = QJsonDocument::fromJson(R"({  "name" :  "a"  })").object();
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::toolDefinitionSize(tool), QByteArray(R"({"name":"a"})").size());
    QCOMPARE(KMcpClientInspectorToolsSizeWidget::toolDefinitionSize(QJsonObject()), QByteArray("{}").size());
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldShowToolsSize()
{
    KMcpClientInspectorToolsSizeWidget w;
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
    const qsizetype smallBytes = KMcpClientInspectorToolsSizeWidget::toolDefinitionSize(tools.at(0).toObject());
    const qsizetype bigBytes = KMcpClientInspectorToolsSizeWidget::toolDefinitionSize(tools.at(1).toObject());
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(1)->data(1, Qt::DisplayRole).toLongLong(), smallBytes);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(1)->data(2, Qt::DisplayRole).toLongLong(), KMcpClientInspectorToolsSizeWidget::estimatedTokens(smallBytes));
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(0)->data(1, Qt::DisplayRole).toLongLong(), bigBytes);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItem(0)->data(2, Qt::DisplayRole).toLongLong(), KMcpClientInspectorToolsSizeWidget::estimatedTokens(bigBytes));

    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(!mSummaryLabel->isHidden());
    const QString summary = mSummaryLabel->text();
    QVERIFY(summary.startsWith(u"2 tools"_s));
    QVERIFY(summary.contains(QString::number(smallBytes + bigBytes)));
    QVERIFY(summary.contains(QString::number(KMcpClientInspectorToolsSizeWidget::estimatedTokens(smallBytes + bigBytes))));
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldUseSingularForOneTool()
{
    KMcpClientInspectorToolsSizeWidget w;
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {"tools": [{"name": "a"}]}})").object());
    QVERIFY(w.findChild<QLabel *>(u"mSummaryLabel"_s)->text().startsWith(u"1 tool,"_s));
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldHideToolsSizeWithoutTools()
{
    KMcpClientInspectorToolsSizeWidget w;
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {"tools": [{"name": "a"}]}})").object());
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 2, "result": {"tools": []}})").object());

    auto mToolsSizeTreeWidget = w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s);
    QCOMPARE(mToolsSizeTreeWidget->topLevelItemCount(), 0);
    QVERIFY(mToolsSizeTreeWidget->isHidden());
    auto mSummaryLabel = w.findChild<QLabel *>(u"mSummaryLabel"_s);
    QVERIFY(mSummaryLabel->isHidden());
    QVERIFY(mSummaryLabel->text().isEmpty());
}

void KMcpClientInspectorToolsSizeWidgetTest::shouldIgnoreInvalidResult()
{
    KMcpClientInspectorToolsSizeWidget w;
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "error": {"code": -32601, "message": "Method not found"}})").object());
    QCOMPARE(w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s)->topLevelItemCount(), 0);
    QVERIFY(w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s)->isHidden());
    QVERIFY(w.findChild<QLabel *>(u"mSummaryLabel"_s)->isHidden());

    w.setResult(QJsonObject());
    QCOMPARE(w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s)->topLevelItemCount(), 0);
}

#include "moc_kmcpclientinspectortoolssizewidgettest.cpp"
