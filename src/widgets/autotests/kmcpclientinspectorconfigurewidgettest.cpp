/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorconfigurewidgettest.h"
#include "kmcpclientinspectorconfigurewidget.h"
#include <QPushButton>
#include <QSignalSpy>
#include <QTest>
QTEST_MAIN(KMcpClientInspectorConfigureWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorConfigureWidgetTest::KMcpClientInspectorConfigureWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorConfigureWidgetTest::shouldHaveDefaultValues()
{
    const KMcpClientInspectorConfigureWidget w;
    auto button = w.findChild<QPushButton *>(u"configure_button"_s);
    QVERIFY(button);
    QVERIFY(!button->text().isEmpty());
}

void KMcpClientInspectorConfigureWidgetTest::shouldEmitConfigureClicked()
{
    KMcpClientInspectorConfigureWidget w;
    QSignalSpy spy(&w, &KMcpClientInspectorConfigureWidget::configureClicked);
    auto button = w.findChild<QPushButton *>(u"configure_button"_s);
    QVERIFY(button);
    QTest::mouseClick(button, Qt::LeftButton);
    QCOMPARE(spy.count(), 1);
}

#include "moc_kmcpclientinspectorconfigurewidgettest.cpp"
