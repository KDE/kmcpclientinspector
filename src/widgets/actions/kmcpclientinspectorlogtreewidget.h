/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#pragma once

#include "libkmcpclientinspectorwidgets_private_export.h"
#include <QJsonObject>
#include <QWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpProtocolClientProtocolManager>
class QTreeView;
class KMcpClientInspectorLogModel;
class KMcpClientInspectorLogSortFilterProxyModel;
class KMcpClientInspectorLogSearchWidget;
class DirectionComboBox;
namespace TextAddonsWidgets
{
class OpenSavedFileFolderWidget;
}
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorLogTreeWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorLogTreeWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                              QWidget *parent = nullptr);
    ~KMcpClientInspectorLogTreeWidget() override;

    // Returns the request logged at index if it can be replayed (sent request with a method and an id), an empty object otherwise
    [[nodiscard]] static QJsonObject replayableRequest(const QModelIndex &index);

Q_SIGNALS:
    void jsonSelected(const QString &json);
    void clearRequested();
    void replayRequested(const QJsonObject &request, bool send);

private:
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotExportRequested();
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotCustomContextMenuRequested(const QPoint &pos);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotCurrentChanged(const QModelIndex &index);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void
    slotMessageLogged(const TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MessageInfo &info);
    LIBKMCPCLIENTINSPECTORWIDGETS_NO_EXPORT void slotUpdateLogStateButton();
    QTreeView *const mTreeView;
    TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *const mProtocolManager;
    KMcpClientInspectorLogModel *const mLogModel;
    KMcpClientInspectorLogSortFilterProxyModel *const mLogSortFilterProxyModel;
    KMcpClientInspectorLogSearchWidget *const mLogSearchWidget;
    DirectionComboBox *const mDirectionComboBox;
    TextAddonsWidgets::OpenSavedFileFolderWidget *const mOpenSavedFileFolderWidget;
};
