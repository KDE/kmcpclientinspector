/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */
#include "kmcpclientinspectorlogtreewidget.h"
#include "actions/kmcpclientinspectorlogsearchwidget.h"
#include "kmcpclientinspectorlogexporter.h"
#include "kmcpclientinspectorlogmodel.h"
#include "kmcpclientinspectorlogsortfilterproxymodel.h"
#include "misc/directioncombobox.h"
#include "misc/kmcpclientinspectorutils.h"
#include <KLocalizedString>
#include <QHBoxLayout>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QMenu>
#include <QTreeView>
#include <QVBoxLayout>
#include <TextAddonsWidgets/OpenSavedFileFolderWidget>
#include <TextAutoGenerateTextMcpProtocolCore/McpServerModel>
using namespace Qt::Literals::StringLiterals;

KMcpClientInspectorLogTreeWidget::KMcpClientInspectorLogTreeWidget(TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager *protocolManager,
                                                                   QWidget *parent)
    : QWidget{parent}
    , mTreeView(new QTreeView(this))
    , mProtocolManager(protocolManager)
    , mLogModel(new KMcpClientInspectorLogModel(this))
    , mLogSortFilterProxyModel(new KMcpClientInspectorLogSortFilterProxyModel(this))
    , mLogSearchWidget(new KMcpClientInspectorLogSearchWidget(this))
    , mDirectionComboBox(new DirectionComboBox(this))
    , mOpenSavedFileFolderWidget(new TextAddonsWidgets::OpenSavedFileFolderWidget(this))
{
    auto mainLayout = new QVBoxLayout(this);
    mainLayout->setObjectName(u"mainLayout"_s);
    mainLayout->setContentsMargins({});

    auto hboxLayout = new QHBoxLayout;
    hboxLayout->setObjectName(u"hboxLayout"_s);
    hboxLayout->setContentsMargins({});

    auto label = new QLabel(i18nc("@label:listbox", "Direction:"), this);
    label->setObjectName(u"label"_s);

    hboxLayout->addWidget(label);
    label->setBuddy(mDirectionComboBox);

    mDirectionComboBox->setObjectName(u"mDirectionComboBox"_s);
    hboxLayout->addWidget(mDirectionComboBox);

    mLogSearchWidget->setObjectName(u"mLogSearchWidget"_s);
    hboxLayout->addWidget(mLogSearchWidget);

    mainLayout->addLayout(hboxLayout);

    mOpenSavedFileFolderWidget->setObjectName(u"mOpenSavedFileFolderWidget"_s);
    mainLayout->addWidget(mOpenSavedFileFolderWidget);

    mTreeView->setObjectName(u"mTreeView"_s);
    mainLayout->addWidget(mTreeView);
    mTreeView->setRootIsDecorated(false);

    mLogSortFilterProxyModel->setSourceModel(mLogModel);

    mTreeView->setModel(mLogSortFilterProxyModel);
    mTreeView->setSortingEnabled(true);
    mTreeView->sortByColumn(KMcpClientInspectorLogModel::LogColumns::Identifier, Qt::AscendingOrder);
    mTreeView->setColumnHidden(KMcpClientInspectorLogModel::LogColumns::Json, true);
    mTreeView->setColumnHidden(KMcpClientInspectorLogModel::LogColumns::DurationValue, true);
    mTreeView->setColumnHidden(KMcpClientInspectorLogModel::LogColumns::DirectionValue, true);
    mTreeView->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(mTreeView, &QTreeView::customContextMenuRequested, this, &KMcpClientInspectorLogTreeWidget::slotCustomContextMenuRequested);
    connect(mLogModel, &KMcpClientInspectorLogModel::rowsInserted, this, &KMcpClientInspectorLogTreeWidget::slotUpdateLogStateButton);
    connect(mLogModel, &KMcpClientInspectorLogModel::rowsRemoved, this, &KMcpClientInspectorLogTreeWidget::slotUpdateLogStateButton);
    connect(mLogModel, &KMcpClientInspectorLogModel::modelReset, this, &KMcpClientInspectorLogTreeWidget::slotUpdateLogStateButton);
    connect(mTreeView->selectionModel(), &QItemSelectionModel::currentChanged, this, &KMcpClientInspectorLogTreeWidget::slotCurrentChanged);
    connect(mProtocolManager,
            &TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::messageLogged,
            this,
            &KMcpClientInspectorLogTreeWidget::slotMessageLogged);
    connect(mLogSearchWidget,
            &KMcpClientInspectorLogSearchWidget::searchTextChanged,
            mLogSortFilterProxyModel,
            &KMcpClientInspectorLogSortFilterProxyModel::setFilterString);
    connect(mLogSearchWidget, &KMcpClientInspectorLogSearchWidget::exportResquested, this, &KMcpClientInspectorLogTreeWidget::slotExportRequested);
    connect(mLogSearchWidget, &KMcpClientInspectorLogSearchWidget::clearRequested, this, [this]() {
        mLogModel->clear();
        Q_EMIT clearRequested();
    });
    connect(mDirectionComboBox, &DirectionComboBox::currentIndexChanged, this, [this]() {
        mLogSortFilterProxyModel->setDirectionType(mDirectionComboBox->type());
    });
}

KMcpClientInspectorLogTreeWidget::~KMcpClientInspectorLogTreeWidget() = default;

void KMcpClientInspectorLogTreeWidget::slotUpdateLogStateButton()
{
    mLogSearchWidget->updateLogStateButton(mLogModel->rowCount() > 0);
}

void KMcpClientInspectorLogTreeWidget::slotExportRequested()
{
    const QString filter = i18n("JSON Files (*.json);;All Files (*)");
    const QString fileName = KMcpClientInspectorUtils::saveTextAs(KMcpClientInspectorLogExporter::toJson(mLogModel->logInfos()), filter, this);
    if (!fileName.isEmpty()) {
        mOpenSavedFileFolderWidget->setUrls({QUrl::fromLocalFile(fileName)}, TextAddonsWidgets::OpenSavedFileFolderWidget::FileType::File);
    }
}

void KMcpClientInspectorLogTreeWidget::slotMessageLogged(const TextAutoGenerateTextMcpProtocolCore::McpProtocolClientProtocolManager::MessageInfo &info)
{
    mLogModel->addLogInfo(info);
}

QJsonObject KMcpClientInspectorLogTreeWidget::replayableRequest(const QModelIndex &index)
{
    if (!index.isValid()) {
        return {};
    }
    if (index.siblingAtColumn(KMcpClientInspectorLogModel::LogColumns::DirectionValue).data().value<KMcpClientInspectorLogModel::DirectionType>()
        != KMcpClientInspectorLogModel::DirectionType::Sent) {
        return {};
    }
    const QJsonObject obj = index.siblingAtColumn(KMcpClientInspectorLogModel::LogColumns::Json).data().toJsonObject();
    // Notifications (no id) and responses to server requests (no method) can't be replayed
    if (!obj.contains("id"_L1) || obj.value("method"_L1).toString().isEmpty()) {
        return {};
    }
    return obj;
}

void KMcpClientInspectorLogTreeWidget::slotCustomContextMenuRequested(const QPoint &pos)
{
    const QJsonObject request = replayableRequest(mTreeView->indexAt(pos));
    if (request.isEmpty()) {
        return;
    }
    const bool initialized = mProtocolManager->isInitialized();
    QMenu menu(this);
    auto replayAction = menu.addAction(QIcon::fromTheme(u"media-playlist-repeat"_s), i18nc("@action", "Replay"), this, [this, request]() {
        Q_EMIT replayRequested(request, true);
    });
    replayAction->setEnabled(initialized);
    auto editAction = menu.addAction(QIcon::fromTheme(u"document-edit"_s), i18nc("@action", "Edit in Raw Request…"), this, [this, request]() {
        Q_EMIT replayRequested(request, false);
    });
    editAction->setEnabled(initialized);
    menu.exec(mTreeView->viewport()->mapToGlobal(pos));
}

void KMcpClientInspectorLogTreeWidget::slotCurrentChanged(const QModelIndex &index)
{
    if (!index.isValid()) {
        Q_EMIT jsonSelected({});
        return;
    }
    const QJsonObject obj = index.siblingAtColumn(KMcpClientInspectorLogModel::LogColumns::Json).data().toJsonObject();
    Q_EMIT jsonSelected(QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Indented)));
}

#include "moc_kmcpclientinspectorlogtreewidget.cpp"
