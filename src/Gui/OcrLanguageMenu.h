/*
 *  SPDX-FileCopyrightText: 2026 Stanislav Nabatnikov <nabatnikov.stas@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#ifndef OCRLANGUAGEMENU_H
#define OCRLANGUAGEMENU_H

#include "SpectacleMenu.h"

#include <QQmlEngine>

class QAction;

class OcrLanguageMenu : public SpectacleMenu
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON
    Q_PROPERTY(QString selectedLanguageCodes READ selectedLanguageCodes NOTIFY selectedLanguageCodesChanged FINAL)

public:
    static OcrLanguageMenu *instance();

    static OcrLanguageMenu *create(QQmlEngine *engine, QJSEngine *)
    {
        auto inst = instance();
        Q_ASSERT(inst);
        Q_ASSERT(inst->thread() == engine->thread());
        QJSEngine::setObjectOwnership(inst, QJSEngine::CppOwnership);
        return inst;
    }

    QString selectedLanguageCodes() const;

Q_SIGNALS:
    void selectedLanguageCodesChanged();

private:
    explicit OcrLanguageMenu(QWidget *parent = nullptr);
    ~OcrLanguageMenu() override;

    Q_SLOT void buildLanguageMenu();
    Q_SLOT void onLanguageToggled(const QString &code, bool checked);
};

#endif // OCRLANGUAGEMENU_H
