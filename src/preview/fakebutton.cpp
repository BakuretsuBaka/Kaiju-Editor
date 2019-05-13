#include <QPainter>
#include <QGraphicsDropShadowEffect>

#include "fakebutton.h"
#include "preview.h"

FakeButton::FakeButton(QWidget *parent) : QAbstractButton(parent) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(6);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);
}

FakeButton::~FakeButton() {
    // TODO - cleanup
}

void FakeButton::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;

    path.addRoundedRect(-8, -8, 59, 38, 8, 8);

    QLinearGradient gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 38));
    gradient.setColorAt(0, QColor("#F0F0F0"));
    gradient.setColorAt(1, QColor("#E9E9EA"));
    p.setClipRect(QRect(0, 0, 59, 38));
    p.setBrush(gradient);

    QPen pen = QPen(QColor("#FFFFFF"));
    pen.setWidthF(2.0);
    pen.setCosmetic(false);

    p.setPen(pen);
    p.drawPath(path);

    // TODO - replace these colors with the correct ones
    if (isDown()) {
        Preview::drawRoundedRectShadow(p, QColor("#849EC6"), QRect(2, 2, 49, 28), 4.0, 6.0);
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
        p.setBrush(QColor(Qt::white));
    } else {
        gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 26));
        gradient.setColorAt(0, QColor("#95B0D3"));
        gradient.setColorAt(1, QColor("#849EC6"));

        p.setBrush(gradient);
    }

    p.setPen(QColor(Qt::transparent));
    p.drawPath(path);
}
