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
#include <QMouseEvent>
#include <QLabel>

#include "infodialog.h"

InfoDialog::InfoDialog(QWidget * parent) : QDialog(parent) {
    _mouseMoveAllowed = false;
    setModal(false);

    _closebutton = new QPushButton(tr("Close", "Close button in info dialogs"));
    _closebutton->setSizePolicy(QSizePolicy::Maximum, QSizePolicy::Maximum);

    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(_closebutton);

    setLayout(layout);

    connect(_closebutton, &QAbstractButton::clicked, this, &QDialog::accept);
}

InfoDialog::~InfoDialog() {
    delete _closebutton;
}

void InfoDialog::addWidget(QWidget *widget) {
    QVBoxLayout *vlayout = dynamic_cast<QVBoxLayout*>(layout());
    vlayout->insertWidget(vlayout->indexOf(_closebutton), widget);
}

void InfoDialog::addLayout(QLayout *newlayout) {
    QVBoxLayout *vlayout = dynamic_cast<QVBoxLayout*>(layout());
    vlayout->insertLayout(vlayout->indexOf(_closebutton), newlayout);
}

void InfoDialog::addHtml(QString html, int minWidth, int maxWidth) {
    QLabel *info = new QLabel(html);
    info->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    info->setWordWrap(true);
    info->setMinimumWidth(minWidth);
    info->setMaximumWidth(maxWidth);
    info->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);

    addWidget(info);
}

void InfoDialog::show() {
    QWidget::show();
    raise();
    activateWindow();
}

void InfoDialog::mousePressEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton && !_closebutton->underMouse()) {
        _mouseMoveAllowed = true;
        _mouseCoords = event->pos();
    } else {
        _mouseMoveAllowed = false;
    }
}

void InfoDialog::mouseMoveEvent(QMouseEvent *event) {
    if (_mouseMoveAllowed && !_closebutton->underMouse()) {
        move(event->globalPos().x() - _mouseCoords.x(), event->globalPos().y() - _mouseCoords.y());
    }
}

void InfoDialog::mouseReleaseEvent(QMouseEvent *) {
    _mouseMoveAllowed = false;
}
