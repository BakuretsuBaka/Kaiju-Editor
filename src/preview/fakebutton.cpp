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
#include <QGraphicsDropShadowEffect>

#include "fakebutton.h"
#include "preview.h"
#include "../sourcefile.h"

const QColor FakeButton::DEFAULT_DARK_COLOR = QColor("#C4C4C4");
const QColor FakeButton::DEFAULT_MAIN_COLOR = QColor("#E9E9EA");
const QColor FakeButton::DEFAULT_LIGHT_COLOR = QColor(Qt::white);
const QColor FakeButton::DEFAULT_ICONMAIN_COLOR = QColor("#849EC6");
const QColor FakeButton::DEFAULT_ICONLIGHT_COLOR = QColor("#95B0D3");

FakeButton::FakeButton(QWidget *parent) : QAbstractButton(parent) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(6);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);

    updateColors(true);
}

FakeButton::~FakeButton() {
    // TODO - cleanup
}

void FakeButton::setMainColor(QColor value) {
    _main = value;
    update();
}

void FakeButton::setLightColor(QColor value) {
    _light = value;
    update();
}

void FakeButton::setIconMainColor(QColor value) {
    _iconmain = value;
    update();
}

void FakeButton::setIconLightColor(QColor value) {
    _iconlight = value;
    update();
}

void FakeButton::updateColors(bool defaultValue) {
    if (defaultValue) {
        _main = DEFAULT_MAIN_COLOR;
        _light = DEFAULT_LIGHT_COLOR;
        _iconmain = DEFAULT_ICONMAIN_COLOR;
        _iconlight = DEFAULT_ICONLIGHT_COLOR;
    } else {
        _main = SourceFile::bottomcornercolors["main"];
        _light = SourceFile::bottomcornercolors["light"];
        _iconmain = SourceFile::bottomcornercolors["iconmain"];
        _iconlight = SourceFile::bottomcornercolors["iconlight"];
    }
    update();
}

void FakeButton::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;

    path.addRoundedRect(-8, -8, 59, 38, 8, 8);

    QColor adjusted = _main;
    adjusted.setAlphaF(0.8);
    QLinearGradient gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 38));
    gradient.setColorAt(0, Preview::colormix(_main, _light));
    gradient.setColorAt(1, adjusted);
    p.setClipRect(QRect(0, 0, 59, 38));
    p.setBrush(gradient);

    QPen pen = QPen(_light);
    pen.setWidthF(2.0);
    pen.setCosmetic(false);

    p.setPen(pen);
    p.drawPath(path);

    if (isDown()) {
        Preview::drawRoundedRectShadow(p, _iconlight, QRect(2, 2, 49, 28), 4.0, 6.0);
    }

    path = QPainterPath();

    path.moveTo(14, 13);
    path.lineTo(23, 5);
    path.lineTo(31, 13);
    path.lineTo(29, 15);
    path.cubicTo(28, 16, 28, 21, 27, 22);
    path.lineTo(26, 23);
    path.lineTo(18, 23);
    path.quadTo(16, 23, 16, 21);
    path.lineTo(16, 14);

    path.moveTo(20.5, 15.5);
    path.lineTo(25.5, 15.5);
    path.lineTo(25.5, 19.5);
    path.lineTo(20.5, 19.5);
    path.moveTo(28, 24);
    path.lineTo(30, 22);
    path.cubicTo(31, 20, 31, 17, 32, 16);
    path.lineTo(34, 14);
    path.quadTo(36, 14, 36, 16);
    path.cubicTo(33, 18, 35, 21, 38, 18);
    path.lineTo(38, 18);
    path.quadTo(40, 18, 40, 20);
    path.lineTo(38, 22);
    path.cubicTo(37, 23, 33, 23, 32, 24);
    path.lineTo(30, 26);
    path.quadTo(28, 26, 28, 24);

    if (isDown()) {
        p.setBrush(_main);
    } else {
        p.translate(0, 1);
        p.setPen(QColor(Qt::transparent));
        p.setBrush(_light);
        p.drawPath(path);
        p.translate(0, -1);
        gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 26));
        gradient.setColorAt(0, _iconlight);
        gradient.setColorAt(1, _iconmain);

        p.setBrush(gradient);
    }

    p.setPen(QColor(Qt::transparent));
    p.drawPath(path);
}
