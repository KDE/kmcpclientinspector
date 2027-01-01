/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectortoolssizewidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <KLocalizedString>
#include <KTreeWidgetSearchLine>
#include <QHeaderView>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QSplitter>
#include <QTreeWidget>
#include <QVBoxLayout>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorToolsSizeWidget::KMcpClientInspectorToolsSizeWidget(QWidget *parent)
    : QWidget{parent}
    , mSummaryLabel(new QLabel(this))
    , mToolsSizeTreeWidget(new QTreeWidget(this))
    , mJsonPlainTextEditWidget(new JsonPlainTextEditWidget(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mSummaryLabel->setObjectName(u"mSummaryLabel"_s);
    mSummaryLabel->setWordWrap(true);
    mSummaryLabel->setToolTip(i18nc("@info:tooltip",
                                    "Tool definitions are sent to the model with every request. "
                                    "Token count is estimated as one token per four bytes of compact JSON."));

    auto splitter = new QSplitter(this);
    splitter->setOrientation(Qt::Horizontal);
    splitter->setObjectName(u"splitter"_s);
    splitter->setChildrenCollapsible(false);

    auto treeWidgetArea = new QWidget(this);
    treeWidgetArea->setObjectName(u"treeWidgetArea"_s);
    auto treeWidgetAreaLayout = new QVBoxLayout(treeWidgetArea);
    treeWidgetAreaLayout->setContentsMargins({});

    auto searchLineEdit = new KTreeWidgetSearchLine(this, mToolsSizeTreeWidget);
    searchLineEdit->setObjectName(u"searchLineEdit"_s);

    mToolsSizeTreeWidget->setObjectName(u"mToolsSizeTreeWidget"_s);
    mToolsSizeTreeWidget->setRootIsDecorated(false);
    mToolsSizeTreeWidget->setSortingEnabled(true);
    mToolsSizeTreeWidget->setHeaderLabels({i18nc("@title:column", "Tool"), i18nc("@title:column", "Size (bytes)"), i18nc("@title:column", "Estimated Tokens")});
    mToolsSizeTreeWidget->header()->setSectionResizeMode(0, QHeaderView::Stretch);
    treeWidgetAreaLayout->addWidget(searchLineEdit);
    treeWidgetAreaLayout->addWidget(mToolsSizeTreeWidget);
    splitter->addWidget(treeWidgetArea);

    connect(mToolsSizeTreeWidget, &QTreeWidget::itemClicked, this, &KMcpClientInspectorToolsSizeWidget::setToolJson);

    mJsonPlainTextEditWidget->setObjectName(u"jsonPlainTextEditWidget"_s);
    splitter->addWidget(mJsonPlainTextEditWidget);

    mainLayout->addWidget(mSummaryLabel);
    mainLayout->addWidget(splitter, 1);
    setVisible(false);
}

KMcpClientInspectorToolsSizeWidget::~KMcpClientInspectorToolsSizeWidget() = default;

void KMcpClientInspectorToolsSizeWidget::setToolJson(QTreeWidgetItem *item, [[maybe_unused]] int column)
{
    mJsonPlainTextEditWidget->setPlainText(item->data(0, JsonRole).toString());
}

qsizetype KMcpClientInspectorToolsSizeWidget::toolDefinitionSize(const QJsonObject &tool)
{
    return QJsonDocument(tool).toJson(QJsonDocument::Compact).size();
}

qsizetype KMcpClientInspectorToolsSizeWidget::estimatedTokens(qsizetype bytes)
{
    return (bytes + 3) / 4;
}

void KMcpClientInspectorToolsSizeWidget::setResult(const QJsonObject &obj)
{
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
        item->setData(0, JsonRole, QString::fromLatin1(QJsonDocument(tool).toJson(QJsonDocument::Indented)));
        item->setTextAlignment(1, Qt::AlignRight | Qt::AlignVCenter);
        item->setTextAlignment(2, Qt::AlignRight | Qt::AlignVCenter);
    }
    mToolsSizeTreeWidget->setSortingEnabled(true);
    mToolsSizeTreeWidget->sortByColumn(2, Qt::DescendingOrder);

    const bool hasTools = !tools.isEmpty();
    setVisible(hasTools);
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

#include "moc_kmcpclientinspectortoolssizewidget.cpp"
