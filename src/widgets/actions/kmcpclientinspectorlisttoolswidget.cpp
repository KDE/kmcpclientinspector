/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorlisttoolswidget.h"
#include <KLocalizedString>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QTreeWidget>
#include <QVBoxLayout>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorListToolsWidget::KMcpClientInspectorListToolsWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                       QWidget *parent)
    : KMcpClientInspectorResultWidget{protocolManager,
                                      i18nc("@action:button", "List Tools"),
                                      TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType::ListTools,
                                      parent}
    , mSummaryLabel(new QLabel(this))
    , mToolsSizeTreeWidget(new QTreeWidget(this))
{
    mSummaryLabel->setObjectName(u"mSummaryLabel"_s);
    mSummaryLabel->setWordWrap(true);
    mSummaryLabel->setToolTip(i18nc("@info:tooltip",
                                    "Tool definitions are sent to the model with every request. "
                                    "Token count is estimated as one token per four bytes of compact JSON."));

    mToolsSizeTreeWidget->setObjectName(u"mToolsSizeTreeWidget"_s);
    mToolsSizeTreeWidget->setRootIsDecorated(false);
    mToolsSizeTreeWidget->setSortingEnabled(true);
    mToolsSizeTreeWidget->setHeaderLabels({i18nc("@title:column", "Tool"), i18nc("@title:column", "Size (bytes)"), i18nc("@title:column", "Estimated Tokens")});
    mToolsSizeTreeWidget->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    mToolsSizeTreeWidget->setVisible(false);
    mSummaryLabel->setVisible(false);

    auto mainLayout = qobject_cast<QVBoxLayout *>(layout());
    Q_ASSERT(mainLayout);
    mainLayout->insertWidget(1, mSummaryLabel);
    mainLayout->insertWidget(2, mToolsSizeTreeWidget);
}

KMcpClientInspectorListToolsWidget::~KMcpClientInspectorListToolsWidget() = default;

qsizetype KMcpClientInspectorListToolsWidget::toolDefinitionSize(const QJsonObject &tool)
{
    return QJsonDocument(tool).toJson(QJsonDocument::Compact).size();
}

qsizetype KMcpClientInspectorListToolsWidget::estimatedTokens(qsizetype bytes)
{
    return (bytes + 3) / 4;
}

void KMcpClientInspectorListToolsWidget::setResult(const QJsonObject &obj)
{
    showJson(obj);

    mToolsSizeTreeWidget->setSortingEnabled(false);
    mToolsSizeTreeWidget->clear();
    const QJsonArray tools = obj["result"_L1].toObject()["tools"_L1].toArray();
    qsizetype totalBytes = 0;
    for (const QJsonValue &value : tools) {
        const QJsonObject tool = value.toObject();
        const qsizetype bytes = toolDefinitionSize(tool);
        totalBytes += bytes;
        auto item = new QTreeWidgetItem(mToolsSizeTreeWidget);
        item->setText(0, tool["name"_L1].toString());
        item->setData(1, Qt::DisplayRole, bytes);
        item->setData(2, Qt::DisplayRole, estimatedTokens(bytes));
        item->setTextAlignment(1, Qt::AlignRight | Qt::AlignVCenter);
        item->setTextAlignment(2, Qt::AlignRight | Qt::AlignVCenter);
    }
    mToolsSizeTreeWidget->setSortingEnabled(true);
    mToolsSizeTreeWidget->sortByColumn(2, Qt::DescendingOrder);

    const bool hasTools = !tools.isEmpty();
    mToolsSizeTreeWidget->setVisible(hasTools);
    mSummaryLabel->setVisible(hasTools);
    if (hasTools) {
        mSummaryLabel->setText(i18np("%1 tool, about %2 tokens (%3 bytes) added to the model context for each request.",
                                     "%1 tools, about %2 tokens (%3 bytes) added to the model context for each request.",
                                     tools.count(),
                                     estimatedTokens(totalBytes),
                                     totalBytes));
    } else {
        mSummaryLabel->clear();
    }
}

#include "moc_kmcpclientinspectorlisttoolswidget.cpp"
