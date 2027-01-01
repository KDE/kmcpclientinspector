/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectoractiontabwidget.h"
#include "actions/kmcpclientinspectorcalltoolwidget.h"
#include "actions/kmcpclientinspectorcompletewidget.h"
#include "actions/kmcpclientinspectorgetpromptwidget.h"
#include "actions/kmcpclientinspectorinitializewidget.h"
#include "actions/kmcpclientinspectorlistpromptswidget.h"
#include "actions/kmcpclientinspectorlistresourceswidget.h"
#include "actions/kmcpclientinspectorlisttoolswidget.h"
#include "actions/kmcpclientinspectorlogwidget.h"
#include "actions/kmcpclientinspectormessagewidget.h"
#include "actions/kmcpclientinspectorpingwidget.h"
#include "actions/kmcpclientinspectorrawrequestwidget.h"
#include "actions/kmcpclientinspectorreadresourcewidget.h"
#include "actions/kmcpclientinspectorresourcetemplateswidget.h"
#include "actions/kmcpclientinspectorservernotificationwidget.h"
#include "kmcpclientinspector_widget_debug.h"
#include <KLocalizedString>
#include <KNotification>
#include <QTabWidget>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolProgressNotificationParams>
#include <textautogeneratetextmcpprotocolcore_version.h>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorActionTabWidget::KMcpClientInspectorActionTabWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                       QWidget *parent)
    : QWidget{parent}
    , mInitializeWidget(new KMcpClientInspectorInitializeWidget(protocolManager, this))
    , mPingWidget(new KMcpClientInspectorPingWidget(protocolManager, this))
    , mListToolsWidget(new KMcpClientInspectorListToolsWidget(protocolManager, this))
    , mCallToolWidget(new KMcpClientInspectorCallToolWidget(protocolManager, this))
    , mListPromptsWidget(new KMcpClientInspectorListPromptsWidget(protocolManager, this))
    , mGetPromptWidget(new KMcpClientInspectorGetPromptWidget(protocolManager, this))
    , mListResourcesWidget(new KMcpClientInspectorListResourcesWidget(protocolManager, this))
    , mResourceTemplatesWidget(new KMcpClientInspectorResourceTemplatesWidget(protocolManager, this))
    , mReadResourceWidget(new KMcpClientInspectorReadResourceWidget(protocolManager, this))
    , mCompleteWidget(new KMcpClientInspectorCompleteWidget(protocolManager, this))
    , mLogWidget(new KMcpClientInspectorLogWidget(protocolManager, this))
    , mTabWidget(new QTabWidget(this))
    , mMessageWidget(new KMcpClientInspectorMessageWidget(this))
    , mServerNotificationWidget(new KMcpClientInspectorServerNotificationWidget(protocolManager, this))
    , mRawRequestWidget(new KMcpClientInspectorRawRequestWidget(protocolManager, this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName("mainLayout"_L1);
    mainLayout->setContentsMargins({});
    mainLayout->setSpacing(0);

    mInitializeWidget->setObjectName(u"mInitializeWidget"_s);
    mPingWidget->setObjectName(u"mPingWidget"_s);
    mTabWidget->setObjectName(u"mTabWidget"_s);
    mListToolsWidget->setObjectName(u"mListToolsWidget"_s);
    mCallToolWidget->setObjectName(u"mCallToolWidget"_s);
    mListPromptsWidget->setObjectName(u"mListPromptsWidget"_s);
    mGetPromptWidget->setObjectName(u"mGetPromptWidget"_s);
    mListResourcesWidget->setObjectName(u"mListResourcesWidget"_s);
    mResourceTemplatesWidget->setObjectName(u"mResourceTemplatesWidget"_s);
    mReadResourceWidget->setObjectName(u"mReadResourceWidget"_s);
    mCompleteWidget->setObjectName(u"mCompleteWidget"_s);
    mMessageWidget->setObjectName(u"mMessageWidget"_s);
    mServerNotificationWidget->setObjectName(u"mServerNotificationWidget"_s);
    mRawRequestWidget->setObjectName(u"mRawRequestWidget"_s);

    mainLayout->addWidget(mMessageWidget);
    mainLayout->addWidget(mTabWidget);
    mTabWidget->addTab(mInitializeWidget, i18n("Initialize"));
    mTabWidget->addTab(mPingWidget, i18n("Ping"));
    mTabWidget->addTab(mListToolsWidget, i18n("List Tools"));
    mTabWidget->addTab(mCallToolWidget, i18n("Call Tool"));
    mTabWidget->addTab(mListPromptsWidget, i18n("List Prompts"));
    mTabWidget->addTab(mGetPromptWidget, i18n("Get Prompt"));
    mTabWidget->addTab(mListResourcesWidget, i18n("List Resources"));
    mTabWidget->addTab(mReadResourceWidget, i18n("Read Resource"));
    mTabWidget->addTab(mResourceTemplatesWidget, i18n("Resource Templates"));
    mTabWidget->addTab(mCompleteWidget, i18n("Complete"));
    mTabWidget->addTab(mLogWidget, i18n("Log"));
    mTabWidget->addTab(mServerNotificationWidget, i18n("Server Notification"));
    mTabWidget->addTab(mRawRequestWidget, i18n("Raw Request"));

    connect(mLogWidget, &KMcpClientInspectorLogWidget::replayRequested, this, [this](const QJsonObject &request, bool send) {
        mRawRequestWidget->setRequest(request, send);
        mTabWidget->setCurrentWidget(mRawRequestWidget);
    });

    mTabWidget->setTabVisible(mTabWidget->indexOf(mResourceTemplatesWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mListPromptsWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mGetPromptWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mListResourcesWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mReadResourceWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mCallToolWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mListToolsWidget), false);
    mTabWidget->setTabVisible(mTabWidget->indexOf(mCompleteWidget), false);

    connect(protocolManager,
            &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::error,
            this,
            [this, protocolManager](const QString &errorStr) {
                mMessageWidget->setText(errorStr);
                mMessageWidget->animatedShow();
                auto notification = new KNotification(u"server-error"_s, KNotification::CloseOnTimeout);
                const QString serverName = protocolManager->initializeResult().serverInfo().name();
                if (!serverName.isEmpty()) {
                    notification->setTitle(i18n("Error in %1", serverName));
                }
                notification->setText(errorStr);
                notification->sendEvent();
            });

    connect(protocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::initialized, this, [this, protocolManager]() {
        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mResourceTemplatesWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ResourceTemplates));

        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mListPromptsWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListPrompts));

        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mGetPromptWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::GetPrompt));

        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mListResourcesWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources));
        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mReadResourceWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ReadResource));

        mTabWidget->setTabVisible(mTabWidget->indexOf(mCallToolWidget),
                                  protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::CallTool));
        mTabWidget->setTabVisible(
            mTabWidget->indexOf(mListToolsWidget),
            protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListTools));
        mTabWidget->setTabVisible(mTabWidget->indexOf(mCompleteWidget),
                                  protocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Complete));
    });

    connect(protocolManager,
            &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::received,
            this,
            [this](const QJsonObject &obj, TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType type) {
                switch (type) {
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Ping:
                    mPingWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListTools:
                    mListToolsWidget->setResult(obj);
                    mCallToolWidget->setToolsList(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListPrompts:
                    mListPromptsWidget->setResult(obj);
                    mGetPromptWidget->setPromptsList(obj);
                    mCompleteWidget->setPromptsList(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ResourceTemplates:
                    mResourceTemplatesWidget->setResult(obj);
                    mCompleteWidget->setResourceTemplatesList(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Initialize:
                    mInitializeWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources:
                    mListResourcesWidget->setResult(obj);
                    mReadResourceWidget->setResourcesList(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::GetPrompt:
                    mGetPromptWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::CallTool:
                    mCallToolWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ReadResource:
                    mReadResourceWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ServerNotification:
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ServerRequest:
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::SubscribeResource:
                    mReadResourceWidget->setSubscriptionResult(obj, true);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::UnsubscribeResource:
                    mReadResourceWidget->setSubscriptionResult(obj, false);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Complete:
                    mCompleteWidget->setResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::SetLoggingLevel:
                    mServerNotificationWidget->setLoggingLevelResult(obj);
                    break;
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Discover:
                    // TODO
                    break;
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 53)
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::RawRequest:
                    mRawRequestWidget->setResult(obj);
                    break;
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 57)
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::SubscriptionsListen:
                    break;
#endif
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 59)
                // Internal requests of tasks extension: never emitted, final result is emitted with request type
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::GetTask:
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::UpdateTask:
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::CancelTask:
                    break;
#endif
                case TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::Unknown:
                    qCWarning(KMCPCLIENTINSPECTOR_WIDGET_LOG) << "It's a bug. MethodType::Unknown must not used.";
                    break;
                }
            });
}

KMcpClientInspectorActionTabWidget::~KMcpClientInspectorActionTabWidget() = default;

#include "moc_kmcpclientinspectoractiontabwidget.cpp"
