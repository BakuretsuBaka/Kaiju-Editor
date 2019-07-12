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
#include <QDockWidget>
#include <QMainWindow>
#include <QMouseEvent>

#include "consolepad.h"

ConsolePad::ConsolePad(QWidget * parent) : QWidget(parent) {
    _base.load(":/resources/skins/3ds/pad.png");
    _baseup.load(":/resources/skins/3ds/pad-up.png");
    _basedown.load(":/resources/skins/3ds/pad-down.png");
    _baseleft.load(":/resources/skins/3ds/pad-left.png");
    _baseright.load(":/resources/skins/3ds/pad-right.png");

    resize(_base.size());
    setFixedSize(_base.size());

    _container = new QFrame(this);
    _container->resize(_base.size());
    _container->setFixedSize(_base.size());
    
    QIcon icon = makeStripe(QRect(16, 12, 32, 34), true);
    QSize iconsize = icon.availableSizes()[0];

    _up = new QPushButton(_container);
    _up->setCheckable(true);
    _up->setChecked(true);
    _up->resize(iconsize);
    _up->setFixedSize(iconsize);

    _up->setGeometry(32, 0, _up->width(), _up->height());
    _up->setCursor(Qt::PointingHandCursor);
    _up->setIcon(icon);
    _up->setIconSize(iconsize);
    _up->setToolTip(tr("About Kame Editor", "Tooltip for D-Pad up on the left side of the console."));

    icon = makeStripe(QRect(16, 4, 32, 34), true);
    
    _down = new QPushButton(_container);
    _down->setCheckable(true);
    //_down->setChecked(true);
    _down->resize(iconsize);

    _down->setGeometry(32, 63, _down->width(), _down->height());
    _down->setCursor(Qt::PointingHandCursor);
    _down->setIcon(icon);
    _down->setIconSize(iconsize);

    icon = makeStripe(QRect(12, 16, 34, 32), false);
    iconsize = icon.availableSizes()[0];

    _left = new QPushButton(_container);
    _left->setCheckable(true);
    //_left->setChecked(true);
    _left->resize(iconsize);

    _left->setGeometry(0, 32, _left->width(), _left->height());
    _left->setCursor(Qt::PointingHandCursor);
    _left->setIcon(icon);
    _left->setIconSize(iconsize);

    icon = makeStripe(QRect(4, 16, 34, 32), false);

    _right = new QPushButton(_container);
    _right->setCheckable(true);
    //_right->setChecked(true);
    _right->resize(iconsize);

    _right->setGeometry(62, 32, _right->width(), _right->height());
    _right->setCursor(Qt::PointingHandCursor);
    _right->setIcon(icon);
    _right->setIconSize(iconsize);

    _down->setEnabled(false);
    _left->setEnabled(false);
    _right->setEnabled(false);
}

ConsolePad::~ConsolePad() {
    delete _up;
    delete _down;
    delete _left;
    delete _right;
    delete _container;
}

QPushButton *ConsolePad::up() {
    return _up;
}

QPushButton *ConsolePad::down() {
    return _down;
}

QPushButton *ConsolePad::left() {
    return _left;
}

QPushButton *ConsolePad::right() {
    return _right;
}

QIcon ConsolePad::makeStripe(QRect rect, bool isVertical) {
    QPixmap on = QPixmap(rect.width(), rect.height());
    on.fill(QColor(Qt::transparent));

    QPixmap off = QPixmap(rect.width(), rect.height());
    off.fill(QColor(Qt::transparent));

    QPainter p;
    p.begin(&on);
    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;
    path.moveTo(rect.x(), rect.y());
    if (isVertical) {
        path.lineTo(rect.x(), rect.y() + 16);
    } else {
        path.lineTo(rect.x() + 16, rect.y());
    }

    QPen pen = QPen(QColor(Qt::white));
    pen.setWidth(2);
    pen.setCosmetic(true);
    pen.setCapStyle(Qt::RoundCap);
    p.setPen(pen);
    p.drawPath(path);
    p.end();

    p.begin(&off);
    p.setRenderHints(QPainter::Antialiasing);

    pen.setColor(QColor("#BDBDBD"));
    p.setPen(pen);
    p.drawPath(path);
    p.end();

    QIcon icon(on);
    icon.addPixmap(off, QIcon::Normal, QIcon::Off);
    icon.addPixmap(on, QIcon::Normal, QIcon::On);

    return icon;
}

void ConsolePad::updateCheckedUp(bool isVisible) {
    QDockWidget *dockWidget = dynamic_cast<QDockWidget*>(QObject::sender());
    QMainWindow *main = dynamic_cast<QMainWindow*>(dockWidget->parentWidget());
    bool isAvailable = updateChecked(isVisible, dockWidget, main);
    bool oldState = _up->blockSignals(true);
    _up->setChecked(isAvailable);
    _up->blockSignals(oldState);
}

void ConsolePad::updateCheckedDown(bool isVisible) {
    QDockWidget *dockWidget = dynamic_cast<QDockWidget*>(QObject::sender());
    QMainWindow *main = dynamic_cast<QMainWindow*>(dockWidget->parentWidget());
    bool isAvailable = updateChecked(isVisible, dockWidget, main);
    bool oldState = _down->blockSignals(true);
    _down->setChecked(isAvailable);
    _down->blockSignals(oldState);
}

void ConsolePad::updateCheckedLeft(bool isVisible) {
    QDockWidget *dockWidget = dynamic_cast<QDockWidget*>(QObject::sender());
    QMainWindow *main = dynamic_cast<QMainWindow*>(dockWidget->parentWidget());
    bool isAvailable = updateChecked(isVisible, dockWidget, main);
    bool oldState = _left->blockSignals(true);
    _left->setChecked(isAvailable);
    _left->blockSignals(oldState);
}

void ConsolePad::updateCheckedRight(bool isVisible) {
    QDockWidget *dockWidget = dynamic_cast<QDockWidget*>(QObject::sender());
    QMainWindow *main = dynamic_cast<QMainWindow*>(dockWidget->parentWidget());
    bool isAvailable = updateChecked(isVisible, dockWidget, main);
    bool oldState = _right->blockSignals(true);
    _right->setChecked(isAvailable);
    _right->blockSignals(oldState);
}

bool ConsolePad::updateChecked(bool isVisible, QDockWidget *dockWidget, QMainWindow *main) {
    if (main != nullptr && !main->tabifiedDockWidgets(dockWidget).isEmpty()) {
        return true;
    }
    return isVisible;
}

void ConsolePad::mouseMoveEvent(QMouseEvent *event) {
    event->accept();
}

void ConsolePad::paintEvent(QPaintEvent *) {
    QPainter p(this);
    _container->move(0, 0);

    QPixmap button = _base;
    if (_up->isDown()) {
        button = _baseup;
        _container->move(0, -1);
    } else if (_down->isDown()) {
        button = _basedown;
        _container->move(0, 1);
    } else if (_left->isDown()) {
        button = _baseleft;
        _container->move(-1, 0);
    } else if (_right->isDown()) {
        button = _baseright;
        _container->move(1, 0);
    }
    p.drawPixmap(0, 0, width(), height(), button);
}
