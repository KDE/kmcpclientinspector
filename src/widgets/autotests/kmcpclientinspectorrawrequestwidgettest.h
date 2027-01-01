/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include <QObject>

class KMcpClientInspectorRawRequestWidgetTest : public QObject
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorRawRequestWidgetTest(QObject *parent = nullptr);
    ~KMcpClientInspectorRawRequestWidgetTest() override = default;

private Q_SLOTS:
    void shouldHaveDefaultValues();
    void shouldEnableSendButton();
    void shouldSetRequest();
    void shouldShowErrorWhenRequestIsInvalid();
    void shouldIgnoreResultOfOtherRequest();
};
