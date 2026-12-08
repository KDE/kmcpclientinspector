/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorrawrequestwidgettest.h"
#include "actions/kmcpclientinspectorrawrequestwidget.h"
#include "misc/jsonplaintexteditwidget.h"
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

#include "moc_kmcpclientinspectorrawrequestwidgettest.cpp"
