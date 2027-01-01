/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>
class QJsonObject;
class QLabel;
class QTreeWidget;
class JsonPlainTextEditWidget;
class QTreeWidgetItem;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorToolsSizeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorToolsSizeWidget(QWidget *parent = nullptr);
    ~KMcpClientInspectorToolsSizeWidget() override;

    void setResult(const QJsonObject &obj);

    [[nodiscard]] static qsizetype toolDefinitionSize(const QJsonObject &tool);
    [[nodiscard]] static qsizetype estimatedTokens(qsizetype bytes);

    enum ToolsSizeLogRoles {
        JsonRole = Qt::UserRole + 1,
    };

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void setToolJson(QTreeWidgetItem *item, int column);
    QLabel *const mSummaryLabel;
    QTreeWidget *const mToolsSizeTreeWidget;
    JsonPlainTextEditWidget *const mJsonPlainTextEditWidget;
};
