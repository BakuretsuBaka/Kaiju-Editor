#include <QPainter>
#include <QMouseEvent>

#include "consolejoystick.h"

ConsoleJoystick::ConsoleJoystick(QWidget * parent) : QAbstractButton(parent) {
    _base.load(":/resources/skins/3ds/joystick.png");
    QSize size = QSize(_base.width() + 8, _base.height());
    resize(size);
    setFixedSize(size);
    setCheckable(true);
    setChecked(true);
    setCursor(Qt::PointingHandCursor);
}

void ConsoleJoystick::mouseMoveEvent(QMouseEvent *event) {
    event->accept();
}

void ConsoleJoystick::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    float offsetX = isChecked() ? 0 : 8;
    if (isDown()) {
        p.drawPixmap(offsetX, 0, _base.width(), height(), _base);
        p.translate(offsetX, 0);
    } else {
        p.drawPixmap(4, 0, _base.width(), height(), _base);
        p.translate(4, 0);
    }

    p.setPen(QColor("#736D6A"));
    p.setBrush(QColor(Qt::transparent));
    if (isChecked()) {
        p.drawRect(36, 36, 5, 15);
        p.drawRect(44, 36, 5, 15);
    } else {
        QPainterPath path;
        path.moveTo(39, 36);
        path.lineTo(49, 43);
        path.lineTo(39, 50);
        path.lineTo(39, 36);
        p.drawPath(path);
    }
}
