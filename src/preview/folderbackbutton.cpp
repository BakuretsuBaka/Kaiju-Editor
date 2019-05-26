#include <QPainter>

#include "folderbackbutton.h"
#include "preview.h"

FolderBackButton::FolderBackButton(QWidget *parent) : QAbstractButton(parent) {

}

FolderBackButton::~FolderBackButton() {

}

void FolderBackButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;

    path.addRoundedRect(0, 0, 68, 30, 10, 10);

    QColor color1("#68635D");
    QColor color2("#524D47");
    p.setBrush(QColor("#8C8781"));

    if (isDown()) {
        p.setBrush(QColor("#2C2823"));
        color1 = QColor("#2C2823");
        color2 = QColor("#312C26");
    }

    p.setPen(QColor(Qt::transparent));

    p.drawPath(path);
    Preview::drawRoundedRectShadow(p, color1, QRect(0, 2, 68, 30), 10, 4);
    Preview::drawRoundedRectShadow(p, color2, QRect(-6, 6, 80, 30), 10, 6);

    if (!isDown()) {
        p.setBrush(QColor(Qt::transparent));
        p.setPen(QColor("#2C2823"));
        p.drawPath(path);
    }

    path = QPainterPath();

    path.moveTo(26, 7);
    path.lineTo(33, 1);
    path.lineTo(33, 5);
    path.arcTo(29, 5, 13, 12, 90, -180);
    path.lineTo(33, 17);
    path.lineTo(33, 14);
    path.arcTo(31, 8, 8, 6, -90, 180);
    path.lineTo(33, 8);
    path.lineTo(33, 12);
    path.lineTo(26, 7);

    if (!isDown()) {
        p.setPen(QColor(Qt::transparent));
        p.setBrush(QColor("#2C2823"));
        p.drawPath(path);
        p.setBrush(QColor(Qt::white));
        p.translate(0, 1);
    } else {
        p.setBrush(QColor("#E3E3E3"));
        p.translate(0, 2);
    }
    p.drawPath(path);
}
