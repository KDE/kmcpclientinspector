/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorcapabilitywidget.h"
#include <KLocalizedString>
#include <QCheckBox>
#include <QGroupBox>
#include <QHBoxLayout>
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

void KMcpClientInspectorCapabilityWidget::setConnected(bool connected)
{
    for (auto checkBox : {mElicitationSupported, mUrlElicitationSupported, mSamplingSupported, mTasksSupported, mRootsSupported}) {
        checkBox->setEnabled(!connected);
    }
}

void KMcpClientInspectorCapabilityWidget::updateRootsButton()
{
    mConfigureRootsButton->setEnabled(mRootsSupported->isChecked());
}

#include "moc_kmcpclientinspectorcapabilitywidget.cpp"
