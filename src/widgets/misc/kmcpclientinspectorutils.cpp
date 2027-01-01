/*
 * SPDX-FileCopyrightText: 2026-2027 Laurent Montel <montel@kde.org>
 *
 * SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "kmcpclientinspectorutils.h"
#include <KLocalizedString>
#include <KMessageBox>
#include <QFile>
#include <QFileDialog>
#include <QPointer>

[[nodiscard]] bool KMcpClientInspectorUtils::saveToFile(const QString &fileName, const QByteArray &text, QString &errorStr)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        errorStr = file.errorString();
        return false;
    }
    if (file.write(text) == -1) {
        errorStr = file.errorString();
        return false;
    }
    return true;
}

QString KMcpClientInspectorUtils::saveTextAs(const QByteArray &text, const QString &filter, QWidget *parent)
{
    QPointer<QFileDialog> fdlg(new QFileDialog(parent, QString(), QString(), filter));
    fdlg->setAcceptMode(QFileDialog::AcceptSave);
    QString fileName;
    if (fdlg->exec() == QDialog::Accepted && fdlg) {
        fileName = fdlg->selectedFiles().at(0);
        QString errorStr;
        if (!saveToFile(fileName, text, errorStr)) {
            KMessageBox::error(parent,
                               i18n("Could not write the file %1:\n"
                                    "\"%2\" is the detailed error description.",
                                    fileName,
                                    errorStr),
                               i18nc("@title:window", "Save File Error"));
        }
    }
    delete fdlg;
    return fileName;
}
