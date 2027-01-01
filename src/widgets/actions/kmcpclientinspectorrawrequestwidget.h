/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include "kmcpclientinspectoractiontabpagebase.h"
#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QJsonObject>
class JsonPlainTextEditWidget;
class QLabel;
class QPushButton;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorRawRequestWidget : public KMcpClientInspectorActionTabPageBase
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorRawRequestWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                 QWidget *parent = nullptr);
    ~KMcpClientInspectorRawRequestWidget() override;

    void setResult(const QJsonObject &obj);

    // Fill the editor with a previously sent request. "id" is dropped (a new one is assigned when sending).
    void setRequest(const QJsonObject &request, bool send);

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotSendRawRequest();
    JsonPlainTextEditWidget *const mJsonPlainTextEditWidget;
    QPushButton *const mSendRawRequestButton;
    QLabel *const mStatusLabel;
    JsonPlainTextEditWidget *const mResultWidget;
    qint64 mRequestId = -1;
};
