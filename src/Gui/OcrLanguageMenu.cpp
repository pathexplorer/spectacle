/*
 *  SPDX-FileCopyrightText: 2026 Stanislav Nabatnikov <nabatnikov.stas@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

#include "OcrLanguageMenu.h"

#include "OcrManager.h"
#include "SpectacleCore.h"
#include "settings.h"

#include <KLocalizedString>

#include <QAction>

static OcrLanguageMenu *s_instance = nullptr;

OcrLanguageMenu *OcrLanguageMenu::instance()
{
    if (!s_instance && SpectacleCore::instance()) {
        s_instance = new OcrLanguageMenu;
        // Destroy after SpectacleCore, mirroring ExportMenu, to avoid
        // crashes while quitting.
        connect(SpectacleCore::instance(), &QObject::destroyed, qApp, [] {
            if (s_instance) {
                delete s_instance;
                s_instance = nullptr;
            }
        });
    }
    return s_instance;
}

OcrLanguageMenu::OcrLanguageMenu(QWidget *parent)
    : SpectacleMenu(parent)
{
    connect(this, &QMenu::aboutToShow, this, &OcrLanguageMenu::buildLanguageMenu);

    if (auto settings = Settings::self()) {
        connect(settings, &Settings::ocrLanguagesChanged, this, &OcrLanguageMenu::selectedLanguageCodesChanged);
    }
}

OcrLanguageMenu::~OcrLanguageMenu()
{
    s_instance = nullptr;
}

QString OcrLanguageMenu::selectedLanguageCodes() const
{
    return Settings::ocrLanguages().join(QLatin1Char('+'));
}

void OcrLanguageMenu::buildLanguageMenu()
{
    clear();

    auto ocrManager = OcrManager::instance();
    if (!ocrManager) {
        QAction *action = addAction(i18n("OCR engine is not available."));
        action->setEnabled(false);
        return;
    }

    if (!ocrManager->isAvailable()) {
        const bool initializationFailed = ocrManager->status() == OcrManager::OcrStatus::Error;
        QAction *action = addAction(initializationFailed ? i18n("OCR is not available. Please install Tesseract OCR.")
                                                         : i18n("OCR engine is initializing…"));
        action->setEnabled(false);
        return;
    }

    const bool busy = ocrManager->status() == OcrManager::OcrStatus::Processing;
    const QMap<QString, QString> languages = ocrManager->availableLanguagesWithNames();

    if (languages.isEmpty()) {
        QAction *action = addAction(i18n("No OCR language data available."));
        action->setEnabled(false);
        return;
    }

    const QStringList selected = Settings::ocrLanguages();

    for (auto it = languages.cbegin(); it != languages.cend(); ++it) {
        const QString &code = it.key();

        if (code == u"osd"_s) {
            continue;
        }

        QAction *languageAction = addAction(it.value());
        languageAction->setCheckable(true);
        languageAction->setChecked(selected.contains(code));
        languageAction->setEnabled(!busy);

        connect(languageAction, &QAction::toggled, this, [this, code](bool checked) {
            onLanguageToggled(code, checked);
        });
    }
}

void OcrLanguageMenu::onLanguageToggled(const QString &code, bool checked)
{
    auto action = qobject_cast<QAction *>(sender());
    QStringList languages = Settings::ocrLanguages();

    if (checked) {
        if (!languages.contains(code)) {
            languages.append(code);
        }
    } else {
        // Keep at least one language selected
        if (languages.size() <= 1) {
            if (action) {
                const QSignalBlocker blocker(action);
                action->setChecked(true);
            }
            return;
        }
        languages.removeAll(code);
    }

    OcrManager::instance()->setLanguagesByCode(languages);
    Q_EMIT selectedLanguageCodesChanged();
}

#include "moc_OcrLanguageMenu.cpp"
