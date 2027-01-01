/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorrawrequestwidget.h"
#include "misc/jsonplaintexteditwidget.h"
#include <KLocalizedString>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>
#include <textautogeneratetextmcpprotocolcore_version.h>

using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorRawRequestWidget::KMcpClientInspectorRawRequestWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                         QWidget *parent)
    : KMcpClientInspectorActionTabPageBase(protocolManager, parent)
    , mJsonPlainTextEditWidget(new JsonPlainTextEditWidget(this))
    , mSendRawRequestButton(new QPushButton(i18nc("@action:button", "Send Raw Request"), this))
    , mStatusLabel(new QLabel(this))
    , mResultWidget(new JsonPlainTextEditWidget(this))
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
        mSendRawRequestButton->setEnabled(!mJsonPlainTextEditWidget->toPlainText().isEmpty());
        mJsonPlainTextEditWidget->setEnabled(true);
    });
    connect(mProtocolManager, &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::finished, this, [this]() {
        mSendRawRequestButton->setEnabled(false);
        mJsonPlainTextEditWidget->setEnabled(false);
    });
    connect(mSendRawRequestButton, &QPushButton::clicked, this, &KMcpClientInspectorRawRequestWidget::slotSendRawRequest);

    mStatusLabel->setObjectName(u"mStatusLabel"_s);
    mStatusLabel->setWordWrap(true);
    mStatusLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);
    mainLayout->addWidget(mStatusLabel);

    mResultWidget->setObjectName(u"mResultWidget"_s);
    mainLayout->addWidget(mResultWidget);
}

KMcpClientInspectorRawRequestWidget::~KMcpClientInspectorRawRequestWidget() = default;

void KMcpClientInspectorRawRequestWidget::slotSendRawRequest()
{
    mResultWidget->clear();
#if TEXTAUTOGENERATETEXTMCPPROTOCOLCORE_VERSION >= QT_VERSION_CHECK(2, 3, 53)
    QJsonParseError parseError;
    const QJsonDocument doc = QJsonDocument::fromJson(mJsonPlainTextEditWidget->toPlainText().toUtf8(), &parseError);
    if (parseError.error != QJsonParseError::NoError) {
        mStatusLabel->setText(i18n("Invalid JSON: %1", parseError.errorString()));
        return;
    }
    if (!doc.isObject()) {
        mStatusLabel->setText(i18n("Request must be a JSON object."));
        return;
    }
    if (doc.object().value("method"_L1).toString().isEmpty()) {
        mStatusLabel->setText(i18n("Request must contain a \"method\"."));
        return;
    }
    mRequestId = mProtocolManager->sendRawRequest(doc.object());
    if (mRequestId < 0) {
        mStatusLabel->setText(i18n("Request was not sent. Is the client connected?"));
    } else {
        mStatusLabel->setText(i18n("Request sent (id %1).", mRequestId));
    }
#else
    mStatusLabel->setText(i18n("Sending raw requests requires KTextAddons 2.3.53 or later."));
#endif
}

void KMcpClientInspectorRawRequestWidget::setRequest(const QJsonObject &request, bool send)
{
    QJsonObject obj = request;
    obj.remove("id"_L1);
    mStatusLabel->clear();
    mResultWidget->clear();
    mJsonPlainTextEditWidget->setPlainText(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented)));
    if (send) {
        slotSendRawRequest();
    }
}

void KMcpClientInspectorRawRequestWidget::setResult(const QJsonObject &obj)
{
    if (obj.value("id"_L1).toInteger(-1) != mRequestId) {
        return;
    }
    mStatusLabel->clear();
    mResultWidget->setPlainText(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented)));
}

#include "moc_kmcpclientinspectorrawrequestwidget.cpp"
