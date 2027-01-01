/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolUtils>
class QDialog;
class KMessageWidget;
class KMcpClientInspectorServerSettingsWidget;
class KMcpClientInspectorActionTabWidget;
namespace TextAutoGenerateTextMcpProtocolCore
{
class McpServer;
class McpProtocolCreateMessageRequest;
class McpProtocolElicitRequest;
class McpProtocolClientProtocolManager;
}
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorTabPage : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorTabPage(const TextAutoGenerateTextMcpProtocolCore::McpServer &server, QWidget *parent = nullptr);
    ~KMcpClientInspectorTabPage() override;

    [[nodiscard]] TextAutoGenerateTextMcpProtocolCore::McpServer server() const;
    void setServer(const TextAutoGenerateTextMcpProtocolCore::McpServer &server);

    void updateRequestTimeout();

Q_SIGNALS:
    void started();
    void finished();
    void serverModified(const TextAutoGenerateTextMcpProtocolCore::McpServer &server);

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotElicitationRequested(const TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::RequestId &id,
                                                                          const TextAutoGenerateTextMcpProtocolCore::McpProtocolElicitRequest &request);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotSamplingRequested(const TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::RequestId &id,
                                                                       const TextAutoGenerateTextMcpProtocolCore::McpProtocolCreateMessageRequest &request);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotElicitationCompleted(const QString &elicitationId);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void showUserRequestDialog(QDialog *dialog,
                                                                       const TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::RequestId &id);
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *const mProtocolManager;
    KMcpClientInspectorServerSettingsWidget *const mServerSettings;
    KMcpClientInspectorActionTabWidget *const mActionTabWidget;
    KMessageWidget *const mElicitationCompletedWidget;
};
