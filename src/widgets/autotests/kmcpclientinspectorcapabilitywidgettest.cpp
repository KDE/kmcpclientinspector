/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorcapabilitywidgettest.h"
#include "common/kmcpclientinspectorcapabilitywidget.h"
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QSignalSpy>
#include <QTest>
#include <QToolButton>
#include <QVBoxLayout>
QTEST_MAIN(KMcpClientInspectorCapabilityWidgetTest)
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorCapabilityWidgetTest::KMcpClientInspectorCapabilityWidgetTest(QObject *parent)
    : QObject{parent}
{
}

void KMcpClientInspectorCapabilityWidgetTest::shouldHaveDefaultValues()
{
    const KMcpClientInspectorCapabilityWidget w;
    QVERIFY(w.elicitationSupport());
    QVERIFY(w.urlElicitationSupport());
    QVERIFY(w.rootsSupport());
    QVERIFY(w.samplingSupport());
    QVERIFY(w.tasksSupport());

    auto mainLayout = w.findChild<QVBoxLayout *>(u"mainLayout"_s);
    QVERIFY(mainLayout);
    QCOMPARE(mainLayout->contentsMargins(), QMargins());

    auto groupBox = w.findChild<QGroupBox *>(u"groupBox"_s);
    QVERIFY(groupBox);
    QVERIFY(!groupBox->title().isEmpty());

    auto mElicitationSupported = w.findChild<QCheckBox *>(u"mElicitationSupported"_s);
    QVERIFY(mElicitationSupported);
    QVERIFY(mElicitationSupported->isChecked());
    QVERIFY(!mElicitationSupported->text().isEmpty());

    auto mUrlElicitationSupported = w.findChild<QCheckBox *>(u"mUrlElicitationSupported"_s);
    QVERIFY(mUrlElicitationSupported);
    QVERIFY(mUrlElicitationSupported->isChecked());
    QVERIFY(!mUrlElicitationSupported->text().isEmpty());

    auto mRootsSupported = w.findChild<QCheckBox *>(u"mRootsSupported"_s);
    QVERIFY(mRootsSupported);
    QVERIFY(mRootsSupported->isChecked());
    QVERIFY(!mRootsSupported->text().isEmpty());

    auto mConfigureRootsButton = w.findChild<QToolButton *>(u"mConfigureRootsButton"_s);
    QVERIFY(mConfigureRootsButton);
    QVERIFY(mConfigureRootsButton->isEnabled());
    QVERIFY(!mConfigureRootsButton->toolTip().isEmpty());

    auto mSamplingSupported = w.findChild<QCheckBox *>(u"mSamplingSupported"_s);
    QVERIFY(mSamplingSupported);
    QVERIFY(mSamplingSupported->isChecked());
    QVERIFY(!mSamplingSupported->text().isEmpty());

    auto mTasksSupported = w.findChild<QCheckBox *>(u"mTasksSupported"_s);
    QVERIFY(mTasksSupported);
    QVERIFY(mTasksSupported->isChecked());
    QVERIFY(!mTasksSupported->text().isEmpty());
    QVERIFY(!mTasksSupported->toolTip().isEmpty());

    auto mProtocolVersion = w.findChild<QComboBox *>(u"mProtocolVersion"_s);
    QVERIFY(mProtocolVersion);
    QCOMPARE(mProtocolVersion->count(), 6);
    QCOMPARE(mProtocolVersion->currentIndex(), 0);
    QVERIFY(!mProtocolVersion->toolTip().isEmpty());
    QCOMPARE(w.protocolVersion(), TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion::Unknown);
}

void KMcpClientInspectorCapabilityWidgetTest::shouldEnableConfigureRootsButton()
{
    KMcpClientInspectorCapabilityWidget w;
    auto mRootsSupported = w.findChild<QCheckBox *>(u"mRootsSupported"_s);
    auto mConfigureRootsButton = w.findChild<QToolButton *>(u"mConfigureRootsButton"_s);
    mRootsSupported->setChecked(false);
    QVERIFY(!mConfigureRootsButton->isEnabled());
    mRootsSupported->setChecked(true);
    QVERIFY(mConfigureRootsButton->isEnabled());

    QSignalSpy spy(&w, &KMcpClientInspectorCapabilityWidget::configureRootsRequested);
    mConfigureRootsButton->click();
    QCOMPARE(spy.count(), 1);
}

void KMcpClientInspectorCapabilityWidgetTest::shouldDisableCapabilitiesWhenConnected()
{
    KMcpClientInspectorCapabilityWidget w;
    w.setConnected(true);
    for (const auto &name : {u"mElicitationSupported"_s, u"mUrlElicitationSupported"_s, u"mRootsSupported"_s, u"mSamplingSupported"_s, u"mTasksSupported"_s}) {
        QVERIFY(!w.findChild<QCheckBox *>(name)->isEnabled());
    }
    QVERIFY(!w.findChild<QComboBox *>(u"mProtocolVersion"_s)->isEnabled());
    // Roots can be modified when client is connected
    QVERIFY(w.findChild<QToolButton *>(u"mConfigureRootsButton"_s)->isEnabled());

    w.setConnected(false);
    QVERIFY(w.findChild<QCheckBox *>(u"mRootsSupported"_s)->isEnabled());
    QVERIFY(w.findChild<QComboBox *>(u"mProtocolVersion"_s)->isEnabled());
}

void KMcpClientInspectorCapabilityWidgetTest::shouldSetCapabilities()
{
    KMcpClientInspectorCapabilityWidget w;
    w.setElicitationSupport(false);
    w.setUrlElicitationSupport(false);
    w.setRootsSupport(false);
    w.setSamplingSupport(false);
    w.setTasksSupport(false);
    QVERIFY(!w.tasksSupport());
    QVERIFY(!w.elicitationSupport());
    QVERIFY(!w.urlElicitationSupport());
    QVERIFY(!w.rootsSupport());
    QVERIFY(!w.samplingSupport());
    QVERIFY(!w.findChild<QToolButton *>(u"mConfigureRootsButton"_s)->isEnabled());

    w.setElicitationSupport(true);
    w.setUrlElicitationSupport(true);
    w.setRootsSupport(true);
    w.setSamplingSupport(true);
    w.setTasksSupport(true);
    QVERIFY(w.tasksSupport());
    QVERIFY(w.elicitationSupport());
    QVERIFY(w.urlElicitationSupport());
    QVERIFY(w.rootsSupport());
    QVERIFY(w.samplingSupport());
    QVERIFY(w.findChild<QToolButton *>(u"mConfigureRootsButton"_s)->isEnabled());
}

void KMcpClientInspectorCapabilityWidgetTest::shouldSetProtocolVersion()
{
    using ProtocolVersion = TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion;
    KMcpClientInspectorCapabilityWidget w;
    auto mProtocolVersion = w.findChild<QComboBox *>(u"mProtocolVersion"_s);
    w.setProtocolVersion(ProtocolVersion::V2024_11_05);
    QCOMPARE(w.protocolVersion(), ProtocolVersion::V2024_11_05);
    QCOMPARE(mProtocolVersion->currentText(), u"2024-11-05"_s);
    w.setProtocolVersion(ProtocolVersion::V2026_07_28);
    QCOMPARE(w.protocolVersion(), ProtocolVersion::V2026_07_28);
    w.setProtocolVersion(ProtocolVersion::Unknown);
    QCOMPARE(w.protocolVersion(), ProtocolVersion::Unknown);
    QCOMPARE(mProtocolVersion->currentIndex(), 0);
}

#include "moc_kmcpclientinspectorcapabilitywidgettest.cpp"
