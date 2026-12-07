/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorrawrequestwidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <QVBoxLayout>

using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorRawRequestWidget::KMcpClientInspectorRawRequestWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                         QWidget *parent)
    : KMcpClientInspectorActionTabPageBase(protocolManager, parent)
    , mJsonPlainTextEditWidget(new JsonPlainTextEditWidget(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    mJsonPlainTextEditWidget->setObjectName(u"mJsonPlainTextEditWidget"_s);
    mainLayout->addWidget(mJsonPlainTextEditWidget);

    // TODO add send Request
}

KMcpClientInspectorRawRequestWidget::~KMcpClientInspectorRawRequestWidget() = default;

#include "moc_kmcpclientinspectorrawrequestwidget.cpp"
