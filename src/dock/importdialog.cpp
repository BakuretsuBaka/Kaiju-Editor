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

#include <QHBoxLayout>

#include "importdialog.h"
#include "icons/folder.h"
#include "../color.h"

ImportDialog::ImportDialog(QWidget *parent) : QDialog(parent) {
    setWindowTitle(tr("Import Theme Archive", "Import dialog title"));
    setMinimumWidth(400);
    _inputlabel = new QLabel();
    QLabel *resourcesLabel = new QLabel(tr("Resources folder:", "Label for selecting resources path."));
    resourcesLabel->setToolTip(tr("Folder where theme resources like sound effects and images should be stored.", "Tooltip for resources folder selection."));
    QLabel *outputLabel = new QLabel(tr(".rc output path:", "Label for selecting where the rc file should go."));
    outputLabel->setToolTip(tr("Path for the resulting configuration file.", "Tooltip for rc file output path."));

    _inputtype = new QCheckBox(tr("Import from folder", "Text for checkbox for toggling between archive zip and folder input."));

    _inputselect = new QLabel();
    _resourcesselect = new QLabel();
    _outputselect = new QLabel();

    inputTypeChanged(false);

    Folder *folder = new Folder();
    QPixmap pixmap = folder->icon();
    QIcon icon(pixmap);
    QString folderStyle = "background-color:" + Color::MAIN.name();
    _inputbutton = new QPushButton();
    _inputbutton->setStyleSheet(folderStyle);
    _inputbutton->setIcon(icon);
    _inputbutton->setIconSize(pixmap.rect().size());
    _resourcesbutton = new QPushButton();
    _resourcesbutton->setStyleSheet(folderStyle);
    _resourcesbutton->setIcon(icon);
    _resourcesbutton->setIconSize(pixmap.rect().size());
    _outputbutton = new QPushButton();
    _outputbutton->setStyleSheet(folderStyle);
    _outputbutton->setIcon(icon);
    _outputbutton->setIconSize(pixmap.rect().size());

    QHBoxLayout *inputLayout = new QHBoxLayout();
    inputLayout->addWidget(_inputlabel);
    inputLayout->addWidget(_inputselect, 1);
    inputLayout->addWidget(_inputbutton);

    QHBoxLayout *resourcesLayout = new QHBoxLayout();
    resourcesLayout->addWidget(resourcesLabel);
    resourcesLayout->addWidget(_resourcesselect, 1);
    resourcesLayout->addWidget(_resourcesbutton);

    QHBoxLayout *outputLayout = new QHBoxLayout();
    outputLayout->addWidget(outputLabel);
    outputLayout->addWidget(_outputselect, 1);
    outputLayout->addWidget(_outputbutton);

    _cancelbutton = new QPushButton(tr("Cancel", "cancel button"));
    _importbutton = new QPushButton(tr("Import", "import button"));
    _importbutton->setEnabled(false);

    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->addWidget(_cancelbutton);
    controlsLayout->addWidget(_importbutton);

    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(_inputtype);
    layout->addLayout(inputLayout);
    layout->addLayout(resourcesLayout);
    layout->addLayout(outputLayout);
    layout->addLayout(controlsLayout);

    setLayout(layout);

    connect(_inputtype, &QCheckBox::toggled, this, &ImportDialog::inputTypeChanged);
    connect(_cancelbutton, &QAbstractButton::clicked, this, &ImportDialog::cancel);
    connect(_importbutton, &QAbstractButton::clicked, this, &ImportDialog::import);
    connect(_inputbutton, &QAbstractButton::clicked, this, &ImportDialog::inputSelected);
    connect(_resourcesbutton, &QAbstractButton::clicked, this, &ImportDialog::resourcesSelected);
    connect(_outputbutton, &QAbstractButton::clicked, this, &ImportDialog::outputSelected);

    delete folder;
}

ImportDialog::~ImportDialog() {
    delete _inputlabel;
    delete _inputtype;
    delete _inputselect;
    delete _resourcesselect;
    delete _outputselect;
    delete _inputbutton;
    delete _resourcesbutton;
    delete _outputbutton;
    delete _cancelbutton;
    delete _importbutton;
}

QString ImportDialog::inputPath() {
    return _inputpath;
}

QString ImportDialog::resourcesPath() {
    return _resourcepath;
}

QString ImportDialog::outputPath() {
    return _outputpath;
}

void ImportDialog::clear() {
    _inputpath = "";
    _outputpath = "";
    _resourcepath = "";
    _inputselect->setText("");
    _inputselect->setToolTip("");
    _outputselect->setText("");
    _outputselect->setToolTip("");
    _resourcesselect->setText("");
    _resourcesselect->setToolTip("");
    _importbutton->setEnabled(false);
}

void ImportDialog::inputTypeChanged(bool enabled) {
    QString label = enabled ? tr("Archive folder:", "Label for selecting folder archive.") : tr("Archive file:", "Label for selecting zip archive.");
    QString tooltip = enabled ? tr("Folder where theme archive files are.", "Tooltip for theme folder archive selection.") : tr(".zip file of the theme archive.", "Tooltip for theme zip archive selection.");
    _inputlabel->setText(label);
    _inputlabel->setToolTip(tooltip);
    QFileInfo input = QFileInfo(_inputpath);
    if (_inputpath.isEmpty() || (input.isDir() && !enabled) || (input.suffix() == "zip" && enabled)) {
        _inputselect->setText("");
        _inputselect->setToolTip("");
    } else {
        _inputselect->setText(_inputpath);
        _inputselect->setToolTip(_inputpath);
    }
}

void ImportDialog::inputSelected() {
    if (_inputtype->isChecked()) {
        QString path = QFileDialog::getExistingDirectory(this, tr("Theme Archive Folder...", "Dialog when choosing the theme folder to import."));
        if (!path.isEmpty()) {
            _inputpath = path;
            _inputselect->setText(_inputpath);
            _inputselect->setToolTip(_inputpath);
            validateImport();
        }
    } else {
        QFileDialog* _fileselect = new QFileDialog();
        _fileselect->setAcceptMode(QFileDialog::AcceptOpen);
        _fileselect->setFileMode(QFileDialog::ExistingFile);
        _fileselect->setOption(QFileDialog::ShowDirsOnly, false);
        _fileselect->setWindowTitle(tr("Theme Archive File...", "Dialog when choosing the theme zip file to import."));
        _fileselect->setDefaultSuffix("zip");
        _fileselect->setNameFilters(QStringList() << tr("Zip Archives (*.zip)"));
        if (_fileselect->exec()) {
            _inputpath = _fileselect->selectedFiles().first();
            _inputselect->setText(_inputpath);
            _inputselect->setToolTip(_inputpath);
            validateImport();
        }
        delete _fileselect;
    }
}

void ImportDialog::outputSelected() {
    QFileDialog* _fileselect = new QFileDialog();
    _fileselect->setAcceptMode(QFileDialog::AcceptSave);
    _fileselect->setFileMode(QFileDialog::AnyFile);
    _fileselect->setOption(QFileDialog::ShowDirsOnly, false);
    _fileselect->setWindowTitle(tr(".rc Output File...", "Dialog when choosing the rc output path to import."));
    _fileselect->setNameFilters(QStringList() << tr("Source Files (*.rc)"));
    if (_fileselect->exec()) {
        _outputpath = _fileselect->selectedFiles().first();
        _outputselect->setText(_outputpath);
        _outputselect->setToolTip(_outputpath);
        validateImport();
    }
    delete _fileselect;
}

void ImportDialog::resourcesSelected() {
    _resourcepath = QFileDialog::getExistingDirectory(this, tr("Resources Folder...", "Dialog when choosing the resources folder to import into."));
    _resourcesselect->setText(_resourcepath);
    _resourcesselect->setToolTip(_resourcepath);
    validateImport();
}

void ImportDialog::validateImport() {
    _importbutton->setEnabled(!(_inputpath.isEmpty() || _outputpath.isEmpty() || _resourcepath.isEmpty()));
}

void ImportDialog::cancel() {
    reject();
}

void ImportDialog::import() {
    accept();
}
