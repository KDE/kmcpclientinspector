/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#pragma once
#include "libkmcpclientinspectorwidgets_private_export.h"
#include <KAboutData>
#include <QWidget>
class KMcpClientInspectorTabWidget;
class KMcpClientInspectorManager;
class KMcpClientInspectorConfigureWidget;
class LIBKMCPCLIENTINSPECTORWIDGETS_TESTS_EXPORT KMcpClientInspectorCentralWidget : public QWidget
{
    Q_OBJECT
public:
    explicit KMcpClientInspectorCentralWidget(const QList<KAboutRelease> &releases, KMcpClientInspectorManager *manager, QWidget *parent = nullptr);
    ~KMcpClientInspectorCentralWidget() override;

    [[nodiscard]] QList<KAboutRelease> releases() const;

    void updateServers();

    void setServerSelected(int index);

Q_SIGNALS:
    void serverChanged(int index);
    void configureClicked();

private:
    KMcpClientInspectorTabWidget *const mTabWidget;
    KMcpClientInspectorConfigureWidget *const mConfigureWidget;
    KMcpClientInspectorManager *const mManager;
    QList<KAboutRelease> mReleases;
};
