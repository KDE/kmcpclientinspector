/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once
#include <QObject>

class KMcpClientInspectorToolsSizeWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorToolsSizeWidgetTest(QObject *parent = nullptr);
    ~KMcpClientInspectorToolsSizeWidgetTest() override = default;

private Q_SLOTS:
    void shouldHaveDefaultValues();
    void shouldEstimateTokens();
    void shouldComputeToolDefinitionSize();
    void shouldShowToolsSize();
    void shouldUseSingularForOneTool();
    void shouldHideToolsSizeWithoutTools();
    void shouldIgnoreInvalidResult();
};
