/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlistresourceswidget.h"
#include <KLocalizedString>
#include <KNotification>
#include <QJsonObject>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorListResourcesWidget::KMcpClientInspectorListResourcesWidget(
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
    QWidget *parent)
    : KMcpClientInspectorResultWidget{protocolManager,
                                      i18nc("@action:button", "List Resources"),
                                      TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources,
                                      parent}
{
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::initialized, this, [this]() {
        if (mProtocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources)) {
            mProtocolManager->executeAction(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources);
        }
    });
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::resourcesListChanged, this, [this]() {
        if (!mProtocolManager->isInitialized()) {
            return;
        }
        auto notification = new KNotification(u"server-resources-updated"_s, KNotification::CloseOnTimeout);
        notification->setTitle(i18n("Resources Updated"));
        notification->setText(i18n("Resources were updated in '%1'.", mProtocolManager->initializeResult().serverInfo().name()));
        notification->sendEvent();
        if (mProtocolManager->serverSupports(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources)) {
            mProtocolManager->executeAction(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListResources);
        }
    });
}

KMcpClientInspectorListResourcesWidget::~KMcpClientInspectorListResourcesWidget() = default;

void KMcpClientInspectorListResourcesWidget::setResult(const QJsonObject &obj)
{
    showJson(obj);
}

#include "moc_kmcpclientinspectorlistresourceswidget.cpp"
