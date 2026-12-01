/*
 * SPDX-FileCopyrightText: 2026 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include <QWidget>

class KMcpClientInspectorConfigureWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorConfigureWidget(QWidget *parent = nullptr);
    ~KMcpClientInspectorConfigureWidget() override;

Q_SIGNALS:
    void configureClicked();
};
