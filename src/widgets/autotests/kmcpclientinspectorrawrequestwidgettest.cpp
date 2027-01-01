/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorrawrequestwidgettest.h"
#include "actions/kmcpclientinspectorrawrequestwidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QTest>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>
#include <TextAutoGenerateTextMcpProtocolCore/McpServer>
QTEST_MAIN(KMcpClientInspectorRawRequestWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorRawRequestWidgetTest::KMcpClientInspectorRawRequestWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorRawRequestWidgetTest::shouldHaveDefaultValues()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorRawRequestWidget w(&manager);

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);
    QCOMPARE(mainLayout->contentsMargins(), QMargins());

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    QVERIFY(mJsonPlainTextEditWidget);
    QVERIFY(mJsonPlainTextEditWidget->toPlainText().isEmpty());

    auto mSendRawRequestButton = w.findChild<QPushButton *>(u"mSendRawRequestButton"_s);
    QVERIFY(mSendRawRequestButton);
    QVERIFY(!mSendRawRequestButton->text().isEmpty());
    QVERIFY(!mSendRawRequestButton->isEnabled());

    auto mStatusLabel = w.findChild<QLabel *>(u"mStatusLabel"_s);
    QVERIFY(mStatusLabel);
    QVERIFY(mStatusLabel->text().isEmpty());
    QVERIFY(mStatusLabel->wordWrap());

    auto mResultWidget = w.findChild<JsonPlainTextEditWidget *>(u"mResultWidget"_s);
    QVERIFY(mResultWidget);
    QVERIFY(mResultWidget->toPlainText().isEmpty());
}

void KMcpClientInspectorRawRequestWidgetTest::shouldShowErrorWhenRequestIsInvalid()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorRawRequestWidget w(&manager);

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    auto mSendRawRequestButton = w.findChild<QPushButton *>(u"mSendRawRequestButton"_s);
    auto mStatusLabel = w.findChild<QLabel *>(u"mStatusLabel"_s);

    mJsonPlainTextEditWidget->setPlainText(u"{foo"_s);
    mSendRawRequestButton->click();
    QVERIFY(!mStatusLabel->text().isEmpty());

    mStatusLabel->clear();
    mJsonPlainTextEditWidget->setPlainText(u"{\"id\": 1}"_s);
    mSendRawRequestButton->click();
    QVERIFY(!mStatusLabel->text().isEmpty());

    // Client not started
    mStatusLabel->clear();
    mJsonPlainTextEditWidget->setPlainText(u"{\"method\": \"ping\"}"_s);
    mSendRawRequestButton->click();
    QVERIFY(!mStatusLabel->text().isEmpty());
}

void KMcpClientInspectorRawRequestWidgetTest::shouldIgnoreResultOfOtherRequest()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorRawRequestWidget w(&manager);
    // No request sent
    w.setResult(QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 1, "result": {}})").object());
    QVERIFY(w.findChild<JsonPlainTextEditWidget *>(u"mResultWidget"_s)->toPlainText().isEmpty());
}

void KMcpClientInspectorRawRequestWidgetTest::shouldEnableSendButton()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorRawRequestWidget w(&manager);

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    auto mSendRawRequestButton = w.findChild<QPushButton *>(u"mSendRawRequestButton"_s);

    mJsonPlainTextEditWidget->setPlainText(u"{\"jsonrpc\": \"2.0\", \"id\": 1, \"method\": \"ping\"}"_s);
    QVERIFY(mSendRawRequestButton->isEnabled());

    mJsonPlainTextEditWidget->setPlainText(u"   "_s);
    QVERIFY(!mSendRawRequestButton->isEnabled());

    mJsonPlainTextEditWidget->setPlainText(u"foo"_s);
    QVERIFY(mSendRawRequestButton->isEnabled());

    mJsonPlainTextEditWidget->clear();
    QVERIFY(!mSendRawRequestButton->isEnabled());
}

void KMcpClientInspectorRawRequestWidgetTest::shouldSetRequest()
{
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager manager(TextAutoGenerateTextMcpProtocolCore::McpServer{});
    KMcpClientInspectorRawRequestWidget w(&manager);

    auto mJsonPlainTextEditWidget = w.findChild<JsonPlainTextEditWidget *>(u"mJsonPlainTextEditWidget"_s);
    auto mStatusLabel = w.findChild<QLabel *>(u"mStatusLabel"_s);

    const QJsonObject request = QJsonDocument::fromJson(R"({"jsonrpc": "2.0", "id": 5, "method": "tools/call", "params": {"name": "foo"}})").object();
    w.setRequest(request, false);
    const QJsonObject obj = QJsonDocument::fromJson(mJsonPlainTextEditWidget->toPlainText().toUtf8()).object();
    QVERIFY(!obj.contains(u"id"_s));
    QCOMPARE(obj.value(u"method"_s).toString(), u"tools/call"_s);
    QCOMPARE(obj.value(u"params"_s).toObject().value(u"name"_s).toString(), u"foo"_s);
    QVERIFY(mStatusLabel->text().isEmpty());

    // Client not started: sending reports an error
    w.setRequest(request, true);
    QVERIFY(!mStatusLabel->text().isEmpty());
}

#include "moc_kmcpclientinspectorrawrequestwidgettest.cpp"
