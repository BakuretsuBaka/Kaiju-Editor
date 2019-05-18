#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QDebug>

#include "gridicon.h"
#include "preview.h"

GridIcon::GridIcon(QWidget *parent) : QAbstractButton(parent) {
    setFixedSize(Preview::ICON_WIDTH, Preview::ICON_1X_HEIGHT);
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(12);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);
}

GridIcon::~GridIcon() {

}

void GridIcon::mousePressEvent(QMouseEvent *event) {
    qDebug() << "press grid icon";
    event->ignore();
}

void GridIcon::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;

    path.addRoundedRect(0, 0, Preview::ICON_WIDTH, Preview::ICON_HEIGHT, 12, 12);

    QLinearGradient gradient = QLinearGradient(QPointF(0, 0), QPointF(0, Preview::ICON_HEIGHT));
    gradient.setColorAt(1, QColor("#DADADA"));
    gradient.setColorAt(3.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(13.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(0, QColor("#F8F8F8"));

    p.setPen(QColor("#A6A6A6"));
    p.setBrush(gradient);

    p.drawPath(path);

    path = QPainterPath();

    path.addRoundedRect(12, 11, Preview::INNER_ICON_SIZE, Preview::INNER_ICON_SIZE, 4, 4);

    p.setPen(QColor(Qt::transparent));
    p.setBrush(QColor("#4A9A5A"));

    p.drawPath(path);
}
