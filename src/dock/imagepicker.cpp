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
#include <QVBoxLayout>

#include "imagepicker.h"
#include "icons/folder.h"
#include "icons/cross.h"

ImagePicker::ImagePicker(QWidget * parent) : QWidget(parent) {
    _title = new QLabel();
    _infodialog = new InfoDialog(this);
    _infoicon = new InfoIcon();
    _select = new QPushButton();
    _reset = new QPushButton();
    Folder *folder = new Folder();
    Cross *cross = new Cross();
    _filedialog = new QFileDialog();
    _filedialog->setAcceptMode(QFileDialog::AcceptOpen);
    _filedialog->setNameFilters(QStringList() << tr("Image Files (*.png *.jpg *.jpeg *.gif *.bmp)"));
    _filedialog->setWindowTitle(tr("Texture Image Selection", "Title for image selection dialog"));
    QPixmap pixmap = folder->icon();
    QIcon icon(pixmap);
    _select->setIcon(icon);
    _select->setIconSize(pixmap.rect().size());

    QIcon crossicon(cross->icon());
    _reset->setIcon(crossicon);
    _reset->setIconSize(cross->icon().rect().size());

    _select->setObjectName("select");
    _select->setStyleSheet(folder->selectStyle());
    _select->setCursor(Qt::PointingHandCursor);

    _reset->setObjectName("reset");
    _reset->setStyleSheet(
            "QPushButton#reset {border: none; background-color: none; outline: none;}"
            );
    _reset->setCursor(Qt::PointingHandCursor);
    _reset->hide();

    _fileinput = new QLabel(tr("(No file selected)", "Displayed near the file selection icon when no file is selected."));
    _thumbnail = new ThumbnailWidget();
    _caption = new QLabel("");
    QFont font = QFont("Nimbus Sans", 6);
    _caption->setFont(font);

    QHBoxLayout *titlelayout = new QHBoxLayout();
    titlelayout->addWidget(_title);
    titlelayout->addWidget(_infoicon);
    titlelayout->addWidget(_reset);
    titlelayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Preferred));

    QHBoxLayout *hlayout = new QHBoxLayout();

    QVBoxLayout *thumblayout = new QVBoxLayout();
    thumblayout->addWidget(_thumbnail);
    thumblayout->addWidget(_caption, 1, Qt::AlignCenter);

    hlayout->addLayout(thumblayout);
    hlayout->addWidget(_fileinput, 1);
    hlayout->addWidget(_select);

    QVBoxLayout *vlayout = new QVBoxLayout();
    vlayout->setContentsMargins(0, 0, 0, 0);
    vlayout->addLayout(titlelayout);
    vlayout->addLayout(hlayout, 1);

    setLayout(vlayout);

    connect(_select, &QAbstractButton::clicked, this, &ImagePicker::onSelectClicked);
    connect(_thumbnail, &QAbstractButton::clicked, this, &ImagePicker::onSelectClicked);
    connect(_infoicon, &QAbstractButton::clicked, _infodialog, &InfoDialog::show);

    delete folder;
    delete cross;
}

ImagePicker::~ImagePicker() {
    delete _thumbnail;
    delete _select;
    delete _reset;
    delete _fileinput;
    delete _title;
    delete _infoicon;
    delete _caption;
    delete _filedialog;
    delete _infodialog;
}

void ImagePicker::setAccordionWidget(AccordionWidget *widget) {
    connect(this, &ImagePicker::stateChanged, widget, &AccordionWidget::onAvailabilityChanged);
}

void ImagePicker::setTitle(QString value) {
    _title->setText(value);
}

void ImagePicker::setTooltip(QString value) {
    _infoicon->setToolTip(value);
}

void ImagePicker::setInfoDialog(QString value, QString title, int minWidth) {
    _infodialog->setWindowTitle(title);
    _infodialog->addHtml(value, minWidth);
}

void ImagePicker::setDimensions(QSize size) {
    _caption->setText(QString::number(size.width()) + "x" + QString::number(size.height()));
    _thumbnail->setDimensions(size);
    if (_thumbnail->image().isNull()) {
        _fileinput->setText(tr("(No file selected)"));
        _filepath = "";
    }
}

void ImagePicker::onSelectClicked() {
    emit stateChanged(false);

    QString selectedFilter;
    if (_filedialog->exec()) {
        QString fileName = _filedialog->selectedFiles().first();

        setImage(fileName);
    }

    emit stateChanged(true);
}

void ImagePicker::setImage(QString path, bool isUser) {
if (!path.isEmpty()) {
        if (_thumbnail->setImage(path, isUser)) {
            _fileinput->setText(path);
            _filepath = path;
        }
    }
}

void ImagePicker::setClearable(bool value) {
    if (value) {
        _reset->show();
        connect(_reset, &QAbstractButton::clicked, this, &ImagePicker::clearImage);
    } else {
        _reset->hide();
        disconnect(_reset, &QAbstractButton::clicked, this, &ImagePicker::clearImage);
    }
}

void ImagePicker::reset() {
    _thumbnail->reset();
    _filepath = "";
    _fileinput->setText(tr("(No file selected)"));
    update();
}

void ImagePicker::clearImage() {
    reset();
    emit stateChanged(true);
}

QString ImagePicker::filepath() {
    return _filepath;
}
