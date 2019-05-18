#include <QPainter>

#include "zoomoutbutton.h"
#include "preview.h"

ZoomOutButton::ZoomOutButton(QWidget *parent) : QAbstractButton(parent) {

}

ZoomOutButton::~ZoomOutButton() {

}

void ZoomOutButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    if (isDown() && isEnabled()) {
        Preview::drawRoundedRectShadow(p, QColor("#849EC6"), QRect(0, 2, 24, 28), 4.0, 6.0);
    }

    QPainterPath path;

    path.addRoundedRect(6, 10, 12, 12, 3, 3);

    QLinearGradient gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 26));

    if (!isEnabled()) {
        gradient.setColorAt(0, QColor("#3395B0D3"));
        gradient.setColorAt(1, QColor("#33849EC6"));

        p.setBrush(gradient);
    } else if (isDown()) {
        p.setBrush(QColor(Qt::white));
    } else {
        gradient.setColorAt(0, QColor("#95B0D3"));
        gradient.setColorAt(1, QColor("#849EC6"));

        p.setBrush(gradient);
    }
    p.setPen(QColor(Qt::transparent));
    p.drawPath(path);
}
