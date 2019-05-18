#include <math.h>
#include <QGridLayout>
#include <QPushButton>
#include <QMouseEvent>
#include <QDebug>

#include "gridwidget.h"
#include "gridicon.h"
#include "preview.h"

GridWidget::GridWidget(QWidget *parent) : QFrame(parent) {
    QGridLayout *layout = new QGridLayout;
    layout->setContentsMargins(0, 0, 0, 0);

    GridIcon *gridicon = new GridIcon;
    GridIcon *gridicon2 = new GridIcon;
    GridIcon *gridicon3 = new GridIcon;
    _items.append(gridicon);
    _items.append(gridicon2);
    _items.append(gridicon3);

    layout->addWidget(gridicon3, 0, 2);
    layout->addWidget(gridicon2, 0, 1);
    layout->addWidget(gridicon, 0, 0);

    for(int i = 0; i < 237; i++) {
        EmptyIcon *emptyicon = new EmptyIcon;
        _items.append(emptyicon);

        layout->addWidget(emptyicon, 0, i + 3);
    }

    setLayout(layout);

    _scrollpos = 28 + 6; // - 3 * (12 + Preview::ICON_WIDTH);

    setGeometry(_scrollpos, 38, 24 + 240 * (12 + Preview::ICON_WIDTH), 172);

    _animation = new QPropertyAnimation(this, "pos");
    _animation->setDuration(200);
}

GridWidget::~GridWidget() {
    while (!_items.isEmpty()) {
        delete _items.takeFirst();
    }
    delete _animation;
}

void GridWidget::displayArrows() {
    if (_scrollpos >= 28 + 6) {
        emit updateArrows(false, true);
    } else if (_scrollpos <= 28 + 6 - 237 * (12 + Preview::ICON_WIDTH)) {
        emit updateArrows(true, false);
    } else {
        emit updateArrows(true, true);
    }
}

void GridWidget::scroll(int direction) {
    if (_animation->state() != QAbstractAnimation::Running) {
        _animation->setStartValue(QPointF(_scrollpos, pos().y()));
        _scrollpos = std::min(28 + 6, std::max(_scrollpos + direction * 3 * (12 + Preview::ICON_WIDTH), 28 + 6 - 237 * (12 + Preview::ICON_WIDTH)));

        _animation->setEndValue(QPointF(_scrollpos, pos().y()));
        _animation->start();

        displayArrows();        
    }
}

void GridWidget::scrollLeft() {
    scroll(1);
}

void GridWidget::scrollRight() {
    scroll(-1);
}

void GridWidget::mousePressEvent(QMouseEvent *event) {
    qDebug() << "mouse start" << _scrollpos << pos().x();
    _mousex = event->pos().x();
    _mousestart = _mousex;
    emit updateArrows(false, false);
}

void GridWidget::mouseMoveEvent(QMouseEvent *event) {
    qDebug() << "mouse move" << event->pos();
    move(std::min(28 + 6, std::max(pos().x() + event->pos().x() - _mousestart, 28 + 6 - 237 * (12 + Preview::ICON_WIDTH))), pos().y());
}

void GridWidget::mouseReleaseEvent(QMouseEvent *event) {
    qDebug() << "mouse release";
    int posx = pos().x() + event->pos().x() - _mousestart;
    posx = 28 + 6 + round((posx - (28 + 6)) / (12 + Preview::ICON_WIDTH)) * (12 + Preview::ICON_WIDTH);
    _scrollpos = std::min(28 + 6, std::max(posx, 28 + 6 - 237 * (12 + Preview::ICON_WIDTH)));
    move(_scrollpos, pos().y());
    displayArrows();
}
