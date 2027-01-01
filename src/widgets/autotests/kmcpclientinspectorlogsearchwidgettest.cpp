/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlogsearchwidgettest.h"
#include "actions/kmcpclientinspectorlogsearchwidget.h"
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QSignalSpy>
#include <QTest>
#include <qtestmouse.h>
QTEST_MAIN(KMcpClientInspectorLogSearchWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorLogSearchWidgetTest::KMcpClientInspectorLogSearchWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorLogSearchWidgetTest::shouldHaveDefaultValues()
{
    const KMcpClientInspectorLogSearchWidget w;

    auto mainLayout = w.findChild<QHBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);
    QCOMPARE(mainLayout->contentsMargins(), QMargins());

    auto mSearchLineEdit = w.findChild<QLineEdit *>(u"mSearchLineEdit"_s);
    QVERIFY(mSearchLineEdit);
    QVERIFY(mSearchLineEdit->text().isEmpty());
    QVERIFY(!mSearchLineEdit->placeholderText().isEmpty());
    QVERIFY(mSearchLineEdit->isClearButtonEnabled());

    auto mClearButton = w.findChild<QPushButton *>(u"mClearButton"_s);
    QVERIFY(mClearButton);
    QVERIFY(!mClearButton->text().isEmpty());
    QVERIFY(!mClearButton->isEnabled());

    auto mExportButton = w.findChild<QPushButton *>(u"mExportButton"_s);
    QVERIFY(mExportButton);
    QVERIFY(!mExportButton->text().isEmpty());
    QVERIFY(!mExportButton->isEnabled());
}

void KMcpClientInspectorLogSearchWidgetTest::shouldEmitSearchTextChanged()
{
    KMcpClientInspectorLogSearchWidget w;
    const QSignalSpy searchTextChangedSpy(&w, &KMcpClientInspectorLogSearchWidget::searchTextChanged);
    auto mSearchLineEdit = w.findChild<QLineEdit *>(u"mSearchLineEdit"_s);
    mSearchLineEdit->setText(u"foo"_s);
    QCOMPARE(searchTextChangedSpy.count(), 1);
    QCOMPARE(searchTextChangedSpy.at(0).at(0).toString(), u"foo"_s);

    mSearchLineEdit->clear();
    QCOMPARE(searchTextChangedSpy.count(), 2);
    QVERIFY(searchTextChangedSpy.at(1).at(0).toString().isEmpty());
}

void KMcpClientInspectorLogSearchWidgetTest::shouldEmitSearchClearRequested()
{
    KMcpClientInspectorLogSearchWidget w;
    const QSignalSpy clearRequestedSpy(&w, &KMcpClientInspectorLogSearchWidget::clearRequested);
    w.updateLogStateButton(true);
    auto mClearButton = w.findChild<QPushButton *>(u"mClearButton"_s);
    QTest::mouseClick(mClearButton, Qt::LeftButton);
    QCOMPARE(clearRequestedSpy.count(), 1);
}

void KMcpClientInspectorLogSearchWidgetTest::shouldEmitSearchExportRequested()
{
    KMcpClientInspectorLogSearchWidget w;
    const QSignalSpy exportRequestedSpy(&w, &KMcpClientInspectorLogSearchWidget::exportResquested);
    w.updateLogStateButton(true);
    auto mExportButton = w.findChild<QPushButton *>(u"mExportButton"_s);
    QTest::mouseClick(mExportButton, Qt::LeftButton);
    QCOMPARE(exportRequestedSpy.count(), 1);
}

void KMcpClientInspectorLogSearchWidgetTest::shouldUpdateLogStateButton()
{
    KMcpClientInspectorLogSearchWidget w;
    auto mClearButton = w.findChild<QPushButton *>(u"mClearButton"_s);
    auto mExportButton = w.findChild<QPushButton *>(u"mExportButton"_s);

    w.updateLogStateButton(true);
    QVERIFY(mClearButton->isEnabled());
    QVERIFY(mExportButton->isEnabled());

    w.updateLogStateButton(false);
    QVERIFY(!mClearButton->isEnabled());
    QVERIFY(!mExportButton->isEnabled());
}

#include "moc_kmcpclientinspectorlogsearchwidgettest.cpp"
