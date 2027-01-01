/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolPlugin>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolUtils>
#include <TextAutoGenerateTextMcpProtocolCore/McpServer>
namespace TextAutoGenerateTextMcpProtocolCore
{
class McpProtocolClient;
}
class KMcpClientInspectorCapabilityWidget;
class KMcpClientInspectorConnectButtonsWidget;
class KMcpClientInspectorServerInfoWidget;
class QPushButton;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorServerSettingsWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorServerSettingsWidget(const TextAutoGenerateTextMcpProtocolCore::McpServer &server, QWidget *parent = nullptr);
    ~KMcpClientInspectorServerSettingsWidget() override;

    [[nodiscard]] bool elicitationSupport() const;
    [[nodiscard]] bool urlElicitationSupport() const;
    [[nodiscard]] bool rootsSupport() const;
    [[nodiscard]] bool samplingSupport() const;
    [[nodiscard]] bool tasksSupport() const;
    [[nodiscard]] TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion protocolVersion() const;
    [[nodiscard]] QStringList roots() const;

    [[nodiscard]] TextAutoGenerateTextMcpProtocolCore::McpServer server() const;
    void setServer(const TextAutoGenerateTextMcpProtocolCore::McpServer &server);

    void wasDisconnected();

Q_SIGNALS:
    void startStopRequested(bool started);
    void serverModified(const TextAutoGenerateTextMcpProtocolCore::McpServer &server);
    void rootsChanged(const QStringList &roots);

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotConnectRequested();
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotDisconnectRequested();
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotUpdateButtons(bool valid);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotEditServer();
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotConfigureRoots();
    KMcpClientInspectorServerInfoWidget *const mServerInfoWidget;
    QPushButton *const mEditButton;
    KMcpClientInspectorConnectButtonsWidget *const mConnectButtonsWidget;
    KMcpClientInspectorCapabilityWidget *const mCapabilityWidget;
    TextAutoGenerateTextMcpProtocolCore::McpServer mServer;
    bool mConnected = false;
};
