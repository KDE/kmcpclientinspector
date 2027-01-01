/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>

class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorConfigureWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorConfigureWidget(QWidget *parent = nullptr);
    ~KMcpClientInspectorConfigureWidget() override;

Q_SIGNALS:
    void configureClicked();
};
