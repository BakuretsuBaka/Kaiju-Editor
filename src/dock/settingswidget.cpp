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
#include <QFileDialog>

#include "settingswidget.h"
#include "icons/restart.h"
#include "icons/folder.h"
#include "../sourcefile.h"

const QStringList SettingsWidget::LOCALE = QStringList() << "en_US" << "de_DE";
const QStringList SettingsWidget::SKIN = QStringList() << "3ds" << "2ds" << "3dsxl" << "new3dsxl" << "new2dsxl";

SettingsWidget::SettingsWidget(QWidget * parent) : QFrame(parent) {
    QVBoxLayout *layout = new QVBoxLayout();

    QLabel *language = new QLabel(tr("Language: ", "Language selection title"));
    QHBoxLayout *languagelayout = restartLayout(language);

    _languageselect = new QComboBox();
    _languageselect->addItems(QStringList() << tr("English", "Language option") << tr("German", "Language option"));

    int localeIndex = std::max(LOCALE.indexOf(QLocale::system().name()), 0);
    QSettings settings;
    if (settings.contains("locale")) {
        localeIndex = LOCALE.indexOf(settings.value("locale").toString());
    }
    _languageselect->setCurrentIndex(localeIndex);

    QLabel *skin = new QLabel(tr("Console Skin: ", "Title for selecting console appearance."));
    _skinselect = new QComboBox();
    _skinselect->addItems(QStringList() << tr("3DS", "Console skin option") << tr("2DS", "Console skin option") << tr("3DS XL", "Console skin option") << tr("New 3DS XL", "Console skin option") << tr("New 2DS XL", "Console skin option"));

    int skinIndex = 0;
    if (settings.contains("skin")) {
        skinIndex = SKIN.indexOf(settings.value("skin").toString());
    }
    _skinselect->setCurrentIndex(skinIndex);

    _bgmautoplay = new QCheckBox(tr("Autoplay BGM", "Settings option for enabling autoplaying BGMs"));
    if (settings.contains("bgmautoplay") && settings.value("bgmautoplay").toBool()) {
        _bgmautoplay->setChecked(true);
    }

    QLabel *deploy = new QLabel(tr("Deploy Path: ", "Title for deploy path"));
    _deployselect = new QPushButton();
    Folder *folder = new Folder();
    QIcon icon(folder->icon());
    _deployselect->setIcon(icon);
    _deployselect->setIconSize(folder->icon().rect().size());

    _deployselect->setObjectName("select");
    _deployselect->setStyleSheet(folder->selectStyle());
    _deployselect->setCursor(Qt::PointingHandCursor);

    _deploylabel = new QLabel();
    resetPath();

    QHBoxLayout *deploylayout = new QHBoxLayout();
    deploylayout->addWidget(_deployselect);
    deploylayout->addWidget(_deploylabel, 1);

    _savebutton = new QPushButton();
    _savebutton->setText(tr("Save"));
    _savebutton->setEnabled(false);

    _resetbutton = new QPushButton();
    _resetbutton->setText(tr("Reset"));
    _resetbutton->setEnabled(false);

    layout->addLayout(languagelayout);
    layout->addWidget(_languageselect);
    layout->addWidget(skin);
    layout->addWidget(_skinselect);
    layout->addWidget(_bgmautoplay);
    layout->addWidget(deploy);
    layout->addLayout(deploylayout);
    layout->addWidget(_savebutton);
    layout->addWidget(_resetbutton);

    setLayout(layout);

    connect(_savebutton, &QAbstractButton::clicked, this, &SettingsWidget::saveSettings);
    connect(_resetbutton, &QAbstractButton::clicked, this, &SettingsWidget::resetSettings);
    connect(_languageselect, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWidget::enableSave);
    connect(_skinselect, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsWidget::selectSkin);
    connect(_deployselect, &QAbstractButton::clicked, this, &SettingsWidget::selectPath);
    connect(_bgmautoplay, &QCheckBox::toggled, this, &SettingsWidget::toggleBGMAutoplay);
}

SettingsWidget::~SettingsWidget() {
    delete _languageselect;
    delete _skinselect;
    delete _deploylabel;
    delete _deployselect;
    delete _savebutton;
    delete _resetbutton;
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
    _resetbutton->setEnabled(true);
}

void SettingsWidget::saveSettings() {
    QSettings settings;
    settings.setValue("locale", LOCALE[_languageselect->currentIndex()]);
    SourceFile::deploypath = _deploypath;
    settings.setValue("bgmautoplay", _isbgmautoplay);
    settings.setValue("skin", SKIN[_skinselect->currentIndex()]);
    emit bgmAutoplayChanged(_isbgmautoplay);
    _savebutton->setText(tr("Saved"));
    _savebutton->setEnabled(false);
    _resetbutton->setEnabled(false);
}

void SettingsWidget::resetSettings() {
    _deploypath = SourceFile::deploypath;
    if (_deploypath.isEmpty()) {
        resetPath();
    }
    QSettings settings;
    int index = LOCALE.indexOf(settings.value("locale").toString());
    _languageselect->setCurrentIndex(index);
    index = SKIN.indexOf(settings.value("skin").toString());
    _skinselect->setCurrentIndex(index);
    _isbgmautoplay = settings.contains("bgmautoplay") ? settings.value("bgmautoplay").toBool() : false;
    _bgmautoplay->setChecked(_isbgmautoplay);
    _savebutton->setEnabled(false);
    _resetbutton->setEnabled(false);
    emit skinChanged(settings.value("skin").toString());
}

void SettingsWidget::selectPath() {
    QFileDialog *dialog = new QFileDialog();
    dialog->setAcceptMode(QFileDialog::AcceptSave);
    dialog->setNameFilters(QStringList() << tr("Zip archive (*.zip)"));
    dialog->setWindowTitle(tr("Select deploy path", "Title for file dialog to select deploy path"));
    dialog->setDefaultSuffix("zip");

    if (dialog->exec()) {
        _deploypath = dialog->selectedFiles().first();
        _deploylabel->setText(_deploypath);
    }
    SourceFile::recentlyModified = true;
    enableSave(0);
}

void SettingsWidget::selectSkin(int index) {
    emit skinChanged(SKIN[index]);
    enableSave(0);
}

void SettingsWidget::resetPath() {
    _deploylabel->setText(tr("(No file selected)", "Tooltip that shows up when no destination has been selected for the deploy path."));
}

void SettingsWidget::updatePath() {
    if (SourceFile::deploypath.isEmpty()) {
        resetPath();
    } else {
        _deploylabel->setText(SourceFile::deploypath);
    }
}

void SettingsWidget::toggleBGMAutoplay(bool enabled) {
    _isbgmautoplay = enabled;
    enableSave(0);
}
