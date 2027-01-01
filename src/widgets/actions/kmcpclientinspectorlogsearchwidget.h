/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once

#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QWidget>
class QLineEdit;
class QPushButton;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorLogSearchWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorLogSearchWidget(QWidget *parent = nullptr);
    ~KMcpClientInspectorLogSearchWidget() override;

    void updateLogStateButton(bool enabled);

Q_SIGNALS:
    void searchTextChanged(const QString &str);
    void clearRequested();
    void exportResquested();

private:
    QLineEdit *const mSearchLineEdit;
    QPushButton *const mClearButton;
    QPushButton *const mExportButton;
};
