#include <math.h>
#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QRadialGradient>

#include "arrowbutton.h"

ArrowButton::ArrowButton(QWidget *parent) : QAbstractButton(parent) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(24);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);

    setDirection(ArrowButton::Direction::LEFT);

    connect(this, &QAbstractButton::pressed, this, &ArrowButton::startDragTimer);
    connect(this, &QAbstractButton::released, this, &ArrowButton::stopDragTimer);
}

ArrowButton::~ArrowButton() {

}

ArrowButton::Direction ArrowButton::direction() {
    return _direction;
}

void ArrowButton::setDirection(ArrowButton::Direction direction) {
    _direction = direction;

    float posX = 0;
    float radius = 70.0 / sqrt(3);
    float sign = 1;
    if (_direction == ArrowButton::Direction::LEFT) {
        posX = -radius * 1.5;
        sign = -1;
    }

    QRegion clickableMask(QRect(posX - sign, 0, radius * 2, radius * 2), QRegion::Ellipse);

    setMask(clickableMask);
    update();
}

QRect ArrowButton::boundingRect() {
    float radius = 70.0 / sqrt(3);
    return QRect(0, 0, radius * 2, radius * 2);
}

void ArrowButton::startDragTimer() {
    _timerid = startTimer(400);
}

void ArrowButton::stopDragTimer() {
    killTimer(_timerid);
}

void ArrowButton::timerEvent(QTimerEvent *) {
    emit pressedTimer();
}

void ArrowButton::updateVisibility(bool showLeft, bool showRight) {
    if (_direction == ArrowButton::Direction::LEFT) {
        if (showLeft) {
            show();
        } else {
            hide();
        }
    } else {
        if (showRight) {
            show();
        } else {
            hide();
        }
    }
}

void ArrowButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    float offsetX = 0;

    if (isDown()) {
        offsetX = _direction == ArrowButton::Direction::LEFT ? -3 : 3;
    }

    float radius = 70.0 / sqrt(3);
    float center = radius;

    if (_direction == ArrowButton::Direction::LEFT) {
        center = -radius / 2;
    }

    QRadialGradient gradient = QRadialGradient(QPointF(center + offsetX, radius), radius, QPointF(center + offsetX, radius + 10));
    gradient.setColorAt(0, QColor("#DDD9D8D8"));
    gradient.setColorAt(0.75, QColor("#DDD9D8D8"));
    gradient.setColorAt(1, QColor("#DDF4F4F4"));

    p.setPen(QColor(Qt::transparent));
    p.setBrush(gradient);

    float posX = 0;
    float startAngle = 120 * 16;

    if (_direction == ArrowButton::Direction::LEFT) {
        posX = -radius * 1.5;
        startAngle = -60 * 16;
    }

    p.drawChord(QRect(posX + offsetX, 0, radius * 2, radius * 2), startAngle, 120 * 16);

    QPainterPath path;

    path.moveTo(4, 2 + radius);
    path.lineTo(10, 2 + radius);
    path.lineTo(10, 7 + radius);
    path.lineTo(17, 0 + radius);
    path.lineTo(10, -7 + radius);
    path.lineTo(10, -2 + radius);
    path.lineTo(4, -2 + radius);
    path.quadTo(3, -2 + radius, 3, radius);
    path.quadTo(3, 2 + radius, 4, 2 + radius);

    if (_direction == ArrowButton::Direction::LEFT) {
        p.scale(-1, 1);
        p.translate(-offsetX - radius / 2, 0);
    } else {
        p.translate(offsetX, 0);
    }

    p.setBrush(QColor("#9FC0BA"));

    if (isDown()) {
        p.setPen(QColor("#9FC0BA"));
        p.setBrush(QColor("#BEE2DB"));
    }
    p.drawPath(path);
}
