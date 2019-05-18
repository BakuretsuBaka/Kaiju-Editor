#include <QPainter>
#include <QDebug>

#include "emptyicon.h"
#include "preview.h"

EmptyIcon::EmptyIcon(QWidget *parent) : QAbstractButton(parent) {
    setFixedSize(Preview::ICON_WIDTH, Preview::ICON_1X_HEIGHT);
}

EmptyIcon::~EmptyIcon() {

}

void EmptyIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}

void EmptyIcon::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    p.setPen(QColor("#FF0000"));
    p.drawRect(0, 0, Preview::ICON_WIDTH, Preview::ICON_HEIGHT);

    QPainterPath path;

    int posx = (Preview::ICON_WIDTH - Preview::EMPTY_ICON_SIZE) / 2;
    int posy = (Preview::ICON_HEIGHT - Preview::EMPTY_ICON_SIZE) / 2;
    path.addRoundedRect(posx, posy, Preview::EMPTY_ICON_SIZE, Preview::EMPTY_ICON_SIZE, 4, 4);

    p.setPen(QColor("#33FFFFFF"));
    p.setBrush(QColor("#10000000"));
    p.drawPath(path);
}
