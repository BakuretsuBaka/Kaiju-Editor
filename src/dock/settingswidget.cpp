// This file is part of Kame Editor.
// Copyright (C) 2019 beelzy
// 
// Kame Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Kame Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Kame Editor.  If not, see <https://www.gnu.org/licenses/>.

#include <QVBoxLayout>
#include <QComboBox>
#include <QSettings>

#include "settingswidget.h"
#include "icons/restart.h"

const QStringList SettingsWidget::LOCALE = QStringList() << "en_US" << "de_DE";

SettingsWidget::SettingsWidget(QWidget * parent) : QFrame(parent) {
    QVBoxLayout *layout = new QVBoxLayout();

    QLabel *language = new QLabel(tr("Language: "));
    QHBoxLayout *languagelayout = restartLayout(language);

    _languageselect = new QComboBox();
    _languageselect->addItems(QStringList() << tr("English") << tr("German"));

    int localeIndex = std::max(LOCALE.indexOf(QLocale::system().name()), 0);
    QSettings settings;
    if (settings.contains("locale")) {
        localeIndex = LOCALE.indexOf(settings.value("locale").toString());
    }
    _languageselect->setCurrentIndex(localeIndex);

    QLabel *skin = new QLabel(tr("Console Skin: "));
    _skinselect = new QComboBox();
    _skinselect->addItems(QStringList() << tr("3DS"));

    _savebutton = new QPushButton();
    _savebutton->setText(tr("Save"));
    _savebutton->setEnabled(false);

    layout->addLayout(languagelayout);
    layout->addWidget(_languageselect);
    layout->addWidget(skin);
    layout->addWidget(_skinselect);
    layout->addWidget(_savebutton);

    setLayout(layout);

    connect(_savebutton, &QAbstractButton::clicked, this, &SettingsWidget::saveSettings);
    connect(_languageselect, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWidget::enableSave);
}

SettingsWidget::~SettingsWidget() {
    delete _languageselect;
    delete _skinselect;
}

QPixmap SettingsWidget::restartIcon() {
    Restart *restart = new Restart();
    QPixmap icon = restart->icon();
    delete restart;
    return icon;
}

QHBoxLayout *SettingsWidget::restartLayout(QLabel *label) {
    QHBoxLayout *layout = new QHBoxLayout();
    QLabel *icon = new QLabel();
    icon->setPixmap(restartIcon());
    icon->setToolTip(tr("Requires restart to take effect."));
    layout->addWidget(icon);
    layout->addWidget(label, 1);
    return layout;
}

void SettingsWidget::enableSave(int) {
    _savebutton->setEnabled(true);
    _savebutton->setText(tr("Save"));
}

void SettingsWidget::saveSettings() {
    QSettings settings;
    settings.setValue("locale", LOCALE[_languageselect->currentIndex()]);
    _savebutton->setText(tr("Saved"));
    _savebutton->setEnabled(false);
}
