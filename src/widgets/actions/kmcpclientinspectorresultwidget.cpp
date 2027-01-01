/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorresultwidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QPushButton>
#include <QSplitter>
#include <QVBoxLayout>
using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorResultWidget::KMcpClientInspectorResultWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                 const QString &buttonText,
                                                                 TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MethodType type,
                                                                 QWidget *parent)
    : KMcpClientInspectorActionTabPageBase{protocolManager, parent}
    , mJsonPlainTextEditWidget(new JsonPlainTextEditWidget(this))
    , mSplitter(new QSplitter(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mSplitter->setObjectName(u"mSplitter"_s);
    mSplitter->setChildrenCollapsible(false);
    mainLayout->addWidget(mSplitter);
    mSplitter->setOrientation(Qt::Vertical);

    auto mainWidget = new QWidget(this);
    mainWidget->setObjectName(u"mainWidget"_s);

    auto mainWidgetLayout = new QVBoxLayout(mainWidget);
    mainWidgetLayout->setObjectName(u"mainWidgetLayout"_s);
    mainWidgetLayout->setContentsMargins({});

    auto actionButton = new QPushButton(buttonText, this);
    actionButton->setObjectName(u"actionButton"_s);
    connect(actionButton, &QPushButton::clicked, this, [this, type]() {
        mProtocolManager->executeAction(type);
    });
    mainWidgetLayout->addWidget(actionButton);
    actionButton->setEnabled(mProtocolManager->isInitialized());
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::initialized, actionButton, [actionButton]() {
        actionButton->setEnabled(true);
    });
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::finished, actionButton, [actionButton]() {
        actionButton->setEnabled(false);
    });

    mJsonPlainTextEditWidget->setObjectName(u"mJsonPlainTextEditWidget"_s);
    mainWidgetLayout->addWidget(mJsonPlainTextEditWidget);
    mSplitter->addWidget(mainWidget);
}

KMcpClientInspectorResultWidget::~KMcpClientInspectorResultWidget() = default;

void KMcpClientInspectorResultWidget::addWidgetInSplitter(QWidget *w)
{
    mSplitter->addWidget(w);
}

void KMcpClientInspectorResultWidget::setResult(const QJsonObject &obj)
{
    showJson(obj);
}

void KMcpClientInspectorResultWidget::showJson(const QJsonObject &obj)
{
    const QString json = QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented));
    mJsonPlainTextEditWidget->setPlainText(json);
}

#include "moc_kmcpclientinspectorresultwidget.cpp"
