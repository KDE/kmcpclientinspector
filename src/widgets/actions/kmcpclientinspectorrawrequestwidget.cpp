/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorrawrequestwidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <KLocalizedString>
#include <QPushButton>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>

using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorRawRequestWidget::KMcpClientInspectorRawRequestWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                         QWidget *parent)
    : KMcpClientInspectorActionTabPageBase(protocolManager, parent)
    , mJsonPlainTextEditWidget(new JsonPlainTextEditWidget(this))
    , mSendRawRequestButton(new QPushButton(i18nc("@action:button", "Send Raw Request"), this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mJsonPlainTextEditWidget->setObjectName(u"mJsonPlainTextEditWidget"_s);
    mainLayout->addWidget(mJsonPlainTextEditWidget);
    mJsonPlainTextEditWidget->setReadOnly(false);

    mSendRawRequestButton->setObjectName(u"mSendRawRequestButton"_s);
    mainLayout->addWidget(mSendRawRequestButton);
    mSendRawRequestButton->setEnabled(false);
    connect(mJsonPlainTextEditWidget, &JsonPlainTextEditWidget::textChanged, this, [this]() {
        mSendRawRequestButton->setEnabled(!mJsonPlainTextEditWidget->toPlainText().trimmed().isEmpty());
    });

    mJsonPlainTextEditWidget->setEnabled(mProtocolManager->isInitialized());
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::initialized, this, [this]() {
        mSendRawRequestButton->setEnabled(true);
        mJsonPlainTextEditWidget->setEnabled(true);
    });
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::finished, this, [this]() {
        mSendRawRequestButton->setEnabled(false);
        mJsonPlainTextEditWidget->setEnabled(false);
    });
}

KMcpClientInspectorRawRequestWidget::~KMcpClientInspectorRawRequestWidget() = default;

#include "moc_kmcpclientinspectorrawrequestwidget.cpp"
