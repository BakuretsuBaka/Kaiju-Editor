#include <QPainter>
#include <QMouseEvent>

#include "infoicon.h"

InfoIcon::InfoIcon(QWidget *parent) : QAbstractButton(parent) {
    setFixedSize(16, 16);
}

void InfoIcon::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    QPen pen = QPen(QColor("#DAF8E0"));
    pen.setWidth(1.5);
    pen.setCosmetic(true);
    p.setPen(pen);
    p.drawEllipse(1, 1, 14, 14);

    p.setPen(QColor(Qt::transparent));
    p.setBrush(QColor("#DAF8E0"));
    p.drawEllipse(7, 3, 2, 2);
    p.drawRect(7, 7, 2, 6);
}

void InfoIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}
