/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorcentralwidget.h"
#include "kmcpclientinspectorconfigurewidget.h"
#include "kmcpclientinspectorglobalconfig.h"
#include "kmcpclientinspectormanager.h"
#include "kmcpclientinspectortabwidget.h"
#include <QStackedWidget>
#include <QVBoxLayout>
#include <TextAddonsWidgets/WhatsNewMessageNgWidget>
#include <TextAddonsWidgets/WhatsNewNgUtils>

using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorCentralWidget::KMcpClientInspectorCentralWidget(const QList<KAboutRelease> &releases, KMcpClientInspectorManager *manager, QWidget *parent)
    : QWidget{parent}
    , mTabWidget(new KMcpClientInspectorTabWidget(manager, this))
    , mConfigureWidget(new KMcpClientInspectorConfigureWidget(this))
    , mManager(manager)
    , mReleases(releases)
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName("mainLayout"_L1);
    mainLayout->setContentsMargins({});
    mainLayout->setSpacing(0);

    QString newFeaturesMD5;
    if (!mReleases.isEmpty()) {
        newFeaturesMD5 = TextAddonsWidgets::WhatsNewNgUtils::createMD5(mReleases.constFirst().untranslatedDescription());
    }
    if (!newFeaturesMD5.isEmpty()) {
        const QString previousNewFeaturesMD5 = KMcpClientInspectorGlobalConfig::self()->previousNewFeaturesMD5();
        if (!previousNewFeaturesMD5.isEmpty()) {
            const bool hasNewFeature = (previousNewFeaturesMD5 != newFeaturesMD5);
            if (hasNewFeature) {
                auto whatsNewMessageWidget = new TextAddonsWidgets::WhatsNewMessageNgWidget(this);
                whatsNewMessageWidget->setReleases(mReleases);
                whatsNewMessageWidget->setObjectName(u"whatsNewMessageWidget"_s);
                mainLayout->addWidget(whatsNewMessageWidget);
                KMcpClientInspectorGlobalConfig::self()->setPreviousNewFeaturesMD5(newFeaturesMD5);
                KMcpClientInspectorGlobalConfig::self()->save();
                whatsNewMessageWidget->animatedShow();
            }
        } else {
            KMcpClientInspectorGlobalConfig::self()->setPreviousNewFeaturesMD5(newFeaturesMD5);
            KMcpClientInspectorGlobalConfig::self()->save();
        }
    }

    auto stackedWidget = new QStackedWidget(this);
    stackedWidget->setObjectName("stackedWidget"_L1);
    stackedWidget->addWidget(mTabWidget);
    stackedWidget->addWidget(mConfigureWidget);
    stackedWidget->setCurrentWidget(mTabWidget);

    mainLayout->addWidget(stackedWidget);
    connect(mTabWidget, &KMcpClientInspectorTabWidget::currentChanged, this, &KMcpClientInspectorCentralWidget::serverChanged);
    connect(mConfigureWidget, &KMcpClientInspectorConfigureWidget::configureClicked, this, &KMcpClientInspectorCentralWidget::configureClicked);
    connect(mTabWidget, &KMcpClientInspectorTabWidget::hasPagesChanged, this, [this, stackedWidget](bool hasPages) {
        if (hasPages) {
            stackedWidget->setCurrentWidget(mTabWidget);
        } else {
            stackedWidget->setCurrentWidget(mConfigureWidget);
        }
    });
}

KMcpClientInspectorCentralWidget::~KMcpClientInspectorCentralWidget() = default;

QList<KAboutRelease> KMcpClientInspectorCentralWidget::releases() const
{
    return mReleases;
}

void KMcpClientInspectorCentralWidget::updateServers()
{
    mTabWidget->loadServers();
}

void KMcpClientInspectorCentralWidget::setServerSelected(int index)
{
    mTabWidget->setCurrentIndex(index);
}

#include "moc_kmcpclientinspectorcentralwidget.cpp"
