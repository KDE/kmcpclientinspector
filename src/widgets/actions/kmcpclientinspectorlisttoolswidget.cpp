/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlisttoolswidget.h"
#include "actions/kmcpclientinspectortoolssizewidget.h"
#include <KLocalizedString>
#include <QVBoxLayout>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorListToolsWidget::KMcpClientInspectorListToolsWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                       QWidget *parent)
    : KMcpClientInspectorResultWidget{protocolManager,
                                      i18nc("@action:button", "List Tools"),
                                      TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListTools,
                                      parent}
    , mToolsSizeWidget(new KMcpClientInspectorToolsSizeWidget(this))
{
    mToolsSizeWidget->setObjectName(u"mToolsSizeWidget"_s);
    auto mainLayout = qobject_cast<QVBoxLayout *>(layout());
    Q_ASSERT(mainLayout);
    mainLayout->addWidget(mToolsSizeWidget);
}

KMcpClientInspectorListToolsWidget::~KMcpClientInspectorListToolsWidget() = default;

void KMcpClientInspectorListToolsWidget::setResult(const QJsonObject &obj)
{
    showJson(obj);
    mToolsSizeWidget->setResult(obj);
}

#include "moc_kmcpclientinspectorlisttoolswidget.cpp"
