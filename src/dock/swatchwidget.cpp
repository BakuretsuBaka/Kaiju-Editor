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
#include <QPainter>
#include <QToolButton>
#include <QVBoxLayout>

#include "swatchwidget.h"
#include "../color.h"
#include "../appearance.h"

/*
    TRANSLATOR SwatchWidget

    Unused Color - Tooltip that appears next to a ! icon in a color swatch.
    Unknown Color - Tooltip that appears next to a (?) icon in a color swatch.
*/
const char *SwatchWidget::messages[] = {
    QT_TRANSLATE_NOOP("SwatchWidget", "This color appears to be unused. You can modify it, and it will be saved into your theme, but it will not appear in the preview and may not show up on your 3DS."),
    QT_TRANSLATE_NOOP("SwatchWidget", "It is unknown what this color does exactly, so it will not show up in the preview. It may show up on your 3DS or in other editors.")
};

// A small drawing of an eyedropper, in the color of the interface.
static QIcon eyedropperIcon() {
    QPixmap pixmap(32, 32);
    pixmap.fill(Qt::transparent);
    QPainter p(&pixmap);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QPen(Color::MAIN, 3, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
    p.drawPolyline(QPolygon() << QPoint(5, 27) << QPoint(8, 20) << QPoint(19, 9));
    p.drawPolyline(QPolygon() << QPoint(5, 27) << QPoint(12, 24) << QPoint(23, 13));
    p.setPen(QPen(Color::MAIN, 5, Qt::SolidLine, Qt::RoundCap));
    p.drawLine(QPoint(17, 7), QPoint(25, 15));
    p.setBrush(Color::MAIN);
    p.drawEllipse(QPoint(24, 8), 4, 4);
    return QIcon(pixmap);
}

// A cell of the color grid: the name above its swatch and eyedropper.
SwatchWidget::SwatchWidget(QWidget *parent, ColorDialog *dialog) : QWidget(parent) {
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(4, 4, 4, 4);
    layout->setSpacing(3);

    _swatch = new ColorSwatch(this, dialog);
    _swatch->setFixedSize(72, 26);
    _title = new QLabel("");
    _title->setWordWrap(true);
    _indicator = new QLabel("");
    QFontMetrics metrics = QFontMetrics(QFont());
    _title->setMinimumHeight(metrics.height());

    QToolButton *dropper = new QToolButton();
    dropper->setObjectName("eyedropper");
    Appearance::follow(dropper, [dropper]() { dropper->setIcon(eyedropperIcon()); });
    dropper->setIconSize(QSize(16, 16));
    dropper->setCursor(Qt::PointingHandCursor);
    dropper->setToolTip(tr("Pick this color from anywhere on the screen"));
    dropper->setStyleSheet("QToolButton#eyedropper {border: none; padding: 2px;}");
    connect(dropper, &QToolButton::clicked, _swatch, &ColorSwatch::pickFromScreen);

    QHBoxLayout *row = new QHBoxLayout();
    row->setSpacing(4);
    row->addWidget(_swatch);
    row->addWidget(dropper);
    row->addWidget(_indicator, 0, Qt::AlignVCenter);
    row->addStretch();

    layout->addWidget(_title);
    layout->addLayout(row);

    setLayout(layout);
}

SwatchWidget::~SwatchWidget() {
    delete _title;
    delete _indicator;
    delete _swatch;
}

QString SwatchWidget::message(int index) {
    return tr(messages[index]);
}

void SwatchWidget::setTitle(QString value) {
    _title->setText(value);
}

QString SwatchWidget::indicatorMessage() {
    return _indicator->toolTip();
}

void SwatchWidget::setIndicator(QPixmap pixmap, QString tooltip) {
    _indicator->setPixmap(pixmap);
    _indicator->setToolTip(tooltip);
}

QColor SwatchWidget::color() {
    return _swatch->color();
}

void SwatchWidget::setShowAlpha(bool value) {
    _swatch->setShowAlpha(value);
}

void SwatchWidget::setAccordionWidget(AccordionWidget *obj) {
    _swatch->setAccordionWidget(obj);
}

ColorSwatch *SwatchWidget::swatch() {
    return _swatch;
}
