/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlisttoolswidgettest.h"
#include "actions/kmcpclientinspectorlisttoolswidget.h"
#include "actions/kmcpclientinspectortoolssizewidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QJsonDocument>
#include <QJsonObject>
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

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s, Qt::FindDirectChildrenOnly);
    QVERIFY(mainLayout);

    auto actionButton = w.findChild<QPushButton *>(u"actionButton"_s);
    QVERIFY(actionButton);
    QVERIFY(!actionButton->text().isEmpty());

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    QVERIFY(mJsonPlainTextEditWidget);
    QVERIFY(mJsonPlainTextEditWidget->toPlainText().isEmpty());

    auto mToolsSizeWidget = w.findChild<KMcpClientInspectorToolsSizeWidget *>(u"mToolsSizeWidget"_s);
    QVERIFY(mToolsSizeWidget);
    QVERIFY(mainLayout->indexOf(mToolsSizeWidget) >= 0);
}

void KMcpClientInspectorListToolsWidgetTest::shouldShowResult()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorListToolsWidget w(&manager);
    const QJsonObject obj = QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {"tools": [{"name": "a"}, {"name": "b"}]}})").object();
    w.setResult(obj);

    QCOMPARE(QJsonDocument::fromJson(w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s)->toPlainText().toUtf8()).object(), obj);
    // The result is forwarded to the tools size widget
    QCOMPARE(w.findChild<QTreeWidget *>(u"mToolsSizeTreeWidget"_s)->topLevelItemCount(), 2);
}

#include "moc_kmcpclientinspectorlisttoolswidgettest.cpp"
