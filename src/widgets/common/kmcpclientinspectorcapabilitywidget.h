/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolUtils>
class QCheckBox;
class QComboBox;
class QToolButton;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorCapabilityWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorCapabilityWidget(QWidget *parent = nullptr);
    ~KMcpClientInspectorCapabilityWidget() override;

    [[nodiscard]] bool elicitationSupport() const;
    [[nodiscard]] bool urlElicitationSupport() const;
    [[nodiscard]] bool rootsSupport() const;
    [[nodiscard]] bool samplingSupport() const;
    [[nodiscard]] bool tasksSupport() const;

    void setElicitationSupport(bool support);
    void setUrlElicitationSupport(bool support);
    void setRootsSupport(bool support);
    void setSamplingSupport(bool support);
    void setTasksSupport(bool support);

    /*!
     * Protocol version requested when connecting, McpProtocolUtils::ProtocolVersion::Unknown negotiates the newest one.
     */
    [[nodiscard]] TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion protocolVersion() const;
    void setProtocolVersion(TextAutoGenerateTextMcpProtocolCore::McpProtocolUtils::ProtocolVersion version);

    /*!
     * Capabilities can't be changed when client is connected, but roots can still be modified.
     */
    void setConnected(bool connected);

Q_SIGNALS:
    void configureRootsRequested();

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void updateRootsButton();
    QCheckBox *const mElicitationSupported;
    QCheckBox *const mUrlElicitationSupported;
    QCheckBox *const mRootsSupported;
    QCheckBox *const mSamplingSupported;
    QCheckBox *const mTasksSupported;
    QComboBox *const mProtocolVersion;
    QToolButton *const mConfigureRootsButton;
};
