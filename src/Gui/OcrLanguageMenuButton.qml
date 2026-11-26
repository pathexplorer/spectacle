/*
 *  SPDX-FileCopyrightText: 2026 Stanislav Nabatnikov <nabatnikov.stas@gmail.com>
 *
 *  SPDX-License-Identifier: LGPL-2.0-or-later
 */

import QtQuick
import QtQuick.Controls as QQC
import org.kde.kirigami as Kirigami
import org.kde.spectacle.private

QQC.ToolButton {
    id: root

    focusPolicy: Qt.NoFocus
    visible: !SpectacleCore.videoMode && SpectacleCore.ocrAvailable
    enabled: SpectacleCore.ocrStatus !== 1
    display: QQC.ToolButton.TextOnly
    implicitHeight: QmlUtils.iconTextButtonHeight
    text: OcrLanguageMenu.selectedLanguageCodes.split("+").map(code => code.substring(0, 2).toUpperCase()).join("+")
    down: pressed || OcrLanguageMenu.visible
    Accessible.role: Accessible.ButtonMenu
    QQC.ToolTip.text: i18nc("@info:tooltip", "Choose OCR languages")
    onPressed: OcrLanguageMenu.popup(this)
}
