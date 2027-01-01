/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include <QObject>

class KMcpClientInspectorGetPromptWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorGetPromptWidgetTest(QObject *parent = nullptr);
    ~KMcpClientInspectorGetPromptWidgetTest() override = default;

private Q_SLOTS:
    void shouldHaveDefaultValues();
    void shouldUpdatePromptsList();
    void shouldShowResult();
    void shouldShowError();
    void shouldConvertResultToHtml();
};
