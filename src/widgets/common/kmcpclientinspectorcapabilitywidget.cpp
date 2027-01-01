/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorcapabilitywidget.h"
#include <KLocalizedString>
#include <QCheckBox>
#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QToolButton>
#include <QVBoxLayout>
#include <textautogeneratetextmcpprotocolcore_version.h>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorCapabilityWidget::KMcpClientInspectorCapabilityWidget(QWidget *parent)
    : QWidget{parent}
    , mElicitationSupported(new QCheckBox(i18nc("@option:check", "Elicitation"), this))
    , mUrlElicitationSupported(new QCheckBox(i18nc("@option:check", "URL elicitation"), this))
    , mRootsSupported(new QCheckBox(i18nc("@option:check", "Roots"), this))
    , mSamplingSupported(new QCheckBox(i18nc("@option:check", "Sampling"), this))
    , mTasksSupported(new QCheckBox(i18nc("@option:check", "Tasks"), this))
    , mProtocolVersion(new QComboBox(this))
    , mConfigureRootsButton(new QToolButton(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    auto groupBox = new QGroupBox(i18n("Capabilities"), this);
    groupBox->setObjectName(u"groupBox"_s);
    mainLayout->addWidget(groupBox);

    auto vbox = new QVBoxLayout;
    groupBox->setLayout(vbox);

    auto protocolVersionLayout = new QHBoxLayout;
    protocolVersionLayout->setObjectName(u"protocolVersionLayout"_s);
    protocolVersionLayout->setContentsMargins({});
    auto protocolVersionLabel = new QLabel(i18nc("@label:listbox", "Protocol version:"), this);
    protocolVersionLabel->setObjectName(u"protocolVersionLabel"_s);
    protocolVersionLayout->addWidget(protocolVersionLabel);

    mProtocolVersion->setObjectName(u"mProtocolVersion"_s);
    mProtocolVersion->setToolTip(i18nc("@info:tooltip", "Protocol version requested when connecting"));
    protocolVersionLabel->setBuddy(mProtocolVersion);
    using ProtocolVersion = TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion;
    mProtocolVersion->addItem(i18nc("@item:inlistbox protocol version", "Automatic"), QVariant::fromValue(ProtocolVersion::Unknown));
    for (const auto version : {ProtocolVersion::V2026_07_28,
                               ProtocolVersion::V2025_11_25,
                               ProtocolVersion::V2025_06_18,
                               ProtocolVersion::V2025_03_26,
                               ProtocolVersion::V2024_11_05}) {
        mProtocolVersion->addItem(TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::convertProtocolVersionToString(version), QVariant::fromValue(version));
    }
    protocolVersionLayout->addWidget(mProtocolVersion);
    protocolVersionLayout->addStretch(1);
    vbox->addLayout(protocolVersionLayout);
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 60)
    // Protocol version can't be chosen with this version of library
    protocolVersionLabel->setVisible(false);
    mProtocolVersion->setVisible(false);
#endif

    mElicitationSupported->setObjectName(u"mElicitationSupported"_s);
    mElicitationSupported->setChecked(true);
    vbox->addWidget(mElicitationSupported);

    mUrlElicitationSupported->setObjectName(u"mUrlElicitationSupported"_s);
    mUrlElicitationSupported->setChecked(true);
    vbox->addWidget(mUrlElicitationSupported);

    mSamplingSupported->setObjectName(u"mSamplingSupported"_s);
    mSamplingSupported->setChecked(true);
    vbox->addWidget(mSamplingSupported);

    mTasksSupported->setObjectName(u"mTasksSupported"_s);
    mTasksSupported->setChecked(true);
    mTasksSupported->setToolTip(i18nc("@info:tooltip", "Server can continue long requests as tasks (protocol 2026-07-28)"));
    vbox->addWidget(mTasksSupported);
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION < QT_VERSION_CHECK(2, 3, 59)
    // Tasks extension is not supported by this version of library
    mTasksSupported->setVisible(false);
#endif

    mRootsSupported->setObjectName(u"mRootsSupported"_s);
    mRootsSupported->setChecked(true);

    auto rootsLayout = new QHBoxLayout;
    rootsLayout->setObjectName(u"rootsLayout"_s);
    rootsLayout->setContentsMargins({});
    rootsLayout->addWidget(mRootsSupported);

    mConfigureRootsButton->setObjectName(u"mConfigureRootsButton"_s);
    mConfigureRootsButton->setIcon(QIcon::fromTheme(u"document-open-folder"_s));
    mConfigureRootsButton->setToolTip(i18nc("@info:tooltip", "Configure Roots"));
    rootsLayout->addWidget(mConfigureRootsButton);
    rootsLayout->addStretch(1);
    vbox->addLayout(rootsLayout);

    connect(mRootsSupported, &QCheckBox::toggled, this, &KMcpClientInspectorCapabilityWidget::updateRootsButton);
    connect(mConfigureRootsButton, &QToolButton::clicked, this, &KMcpClientInspectorCapabilityWidget::configureRootsRequested);
}

KMcpClientInspectorCapabilityWidget::~KMcpClientInspectorCapabilityWidget() = default;

bool KMcpClientInspectorCapabilityWidget::elicitationSupport() const
{
    return mElicitationSupported->isChecked();
}

bool KMcpClientInspectorCapabilityWidget::urlElicitationSupport() const
{
    return mUrlElicitationSupported->isChecked();
}

bool KMcpClientInspectorCapabilityWidget::rootsSupport() const
{
    return mRootsSupported->isChecked();
}

bool KMcpClientInspectorCapabilityWidget::samplingSupport() const
{
    return mSamplingSupported->isChecked();
}

bool KMcpClientInspectorCapabilityWidget::tasksSupport() const
{
    return mTasksSupported->isChecked();
}

void KMcpClientInspectorCapabilityWidget::setElicitationSupport(bool support)
{
    mElicitationSupported->setChecked(support);
}

void KMcpClientInspectorCapabilityWidget::setUrlElicitationSupport(bool support)
{
    mUrlElicitationSupported->setChecked(support);
}

void KMcpClientInspectorCapabilityWidget::setRootsSupport(bool support)
{
    mRootsSupported->setChecked(support);
}

void KMcpClientInspectorCapabilityWidget::setSamplingSupport(bool support)
{
    mSamplingSupported->setChecked(support);
}

void KMcpClientInspectorCapabilityWidget::setTasksSupport(bool support)
{
    mTasksSupported->setChecked(support);
}

TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion KMcpClientInspectorCapabilityWidget::protocolVersion() const
{
    return mProtocolVersion->currentData().value<TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion>();
}

void KMcpClientInspectorCapabilityWidget::setProtocolVersion(TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion version)
{
    const int index = mProtocolVersion->findData(QVariant::fromValue(version));
    mProtocolVersion->setCurrentIndex(index >= 0 ? index : 0);
}

void KMcpClientInspectorCapabilityWidget::setConnected(bool connected)
{
    for (auto checkBox : {mElicitationSupported, mUrlElicitationSupported, mSamplingSupported, mTasksSupported, mRootsSupported}) {
        checkBox->setEnabled(!connected);
    }
    mProtocolVersion->setEnabled(!connected);
}

void KMcpClientInspectorCapabilityWidget::updateRootsButton()
{
    mConfigureRootsButton->setEnabled(mRootsSupported->isChecked());
}

#include "moc_kmcpclientinspectorcapabilitywidget.cpp"
