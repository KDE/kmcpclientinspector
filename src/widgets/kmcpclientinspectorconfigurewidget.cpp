/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorconfigurewidget.h"
#include <KLocalizedString>
#include <QHBoxLayout>
#include <QPushButton>

using namespace Qt::Literals::StringLiterals;
KMcpClientInspectorConfigureWidget::KMcpClientInspectorConfigureWidget(QWidget *parent)
    : QWidget{parent}
{
    auto hbox = new QHBoxLayout(this);
    hbox->addStretch(1);
    auto button = new QPushButton(i18nc("@action:button", "Configure…"), this);
    button->setObjectName("configure_button"_L1);
    button->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    connect(button, &QAbstractButton::clicked, this, &KMcpClientInspectorConfigureWidget::configureClicked);

    hbox->addWidget(button);
    hbox->addStretch(1);
}

KMcpClientInspectorConfigureWidget::~KMcpClientInspectorConfigureWidget() = default;

#include "moc_kmcpclientinspectorconfigurewidget.cpp"
