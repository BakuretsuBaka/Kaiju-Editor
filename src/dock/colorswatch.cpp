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

#include <QPainter>
#include <QFontMetrics>

#include "colorswatch.h"
#include "../color.h"
#include "../kaiju/extras.h"

ColorSwatch::ColorSwatch(QWidget *parent, ColorDialog *dialog) : QAbstractButton(parent) {
    _showAlpha = false;
    _color = QColor(Qt::transparent);
    QFontMetrics metrics = QFontMetrics(QFont());
    setMinimumSize(QSize(metrics.height(), metrics.height()));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    _dialog = dialog ? dialog : new ColorDialog();
    _dialog->setAlphaEnabled(_showAlpha);

    connect(this, &QAbstractButton::clicked, this, &ColorSwatch::selectColor);
}

ColorSwatch::~ColorSwatch() {
    if (_dialog && _dialog->parent() == nullptr) {
        _dialog->deleteLater();
    }
}

void ColorSwatch::setColor(QColor value) {
    _color = value;

    update();
}

QColor ColorSwatch::color() {
    return _color;
}

void ColorSwatch::setShowAlpha(bool value) {
    _showAlpha = value;
    _dialog->setAlphaEnabled(value);
}

void ColorSwatch::colorSelected(QColor color) {
    setColor(color);
}

void ColorSwatch::dialogCleanup(int) {
    disconnect(_dialog, &ColorDialog::colorSelected, this, &ColorSwatch::colorSelected);
    disconnect(_dialog, &QDialog::finished, this, &ColorSwatch::dialogCleanup);
    disconnect(_dialog, &ColorDialog::colorChanged, this, &ColorSwatch::colorChanged);
    emit stateChanged(true);
}

void ColorSwatch::setAccordionWidget(AccordionWidget *value) {
    _accordionwidget = value;
    connect(this, &ColorSwatch::stateChanged, _accordionwidget, &AccordionWidget::onAvailabilityChanged);
}

ColorDialog *ColorSwatch::dialog() {
    return _dialog;
}

void ColorSwatch::selectColor() {
    connect(_dialog, &ColorDialog::colorSelected, this, &ColorSwatch::colorSelected);
    connect(_dialog, &QDialog::finished, this, &ColorSwatch::dialogCleanup);
    connect(_dialog, &ColorDialog::colorChanged, this, &ColorSwatch::colorChanged);
    emit stateChanged(false);
    // Keep the picker attached to the main window instead of letting it float around.
    if (_dialog->parentWidget() != window()) {
        _dialog->setParent(window(), Qt::Dialog);
        _dialog->setWindowModality(Qt::WindowModal);
    }
    QRect rect(QPoint(), _dialog->sizeHint());
    rect.moveCenter(window()->geometry().center());
    _dialog->setGeometry(rect);
    _dialog->showColor(_color);
}

void ColorSwatch::pickFromScreen() {
    QPointer<ColorSwatch> self(this);
    Extras::pickScreenColor([self](const QColor &picked) {
        if (!self) {
            return;
        }
        QColor color = picked;
        // A screen pixel has no transparency, so a see-through color stays as see-through as it was.
        if (self->_showAlpha && self->_color.alpha() > 0) {
            color.setAlpha(self->_color.alpha());
        }
        // The same steps as choosing it in the color picker.
        emit self->stateChanged(false);
        self->setColor(color);
        emit self->colorChanged(color);
        emit self->stateChanged(true);
    });
}

void ColorSwatch::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    p.fillRect(0, 0, width(), height(), QColor("#303030"));

    p.fillRect(0, 0, width() / 2, height() / 2, QColor("#404040"));
    p.fillRect(width() / 2, height() / 2, width() / 2, height() / 2, QColor("#404040"));

    p.setPen(Color::STRONG);
    p.setBrush(_color);
    p.drawRect(0, 0, width(), height());
}
