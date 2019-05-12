#include <QPainter>
#include <QSizeGrip>
#include <QDebug>

#include "consolewidget.h"

ConsoleWidget::ConsoleWidget(QWidget *parent) : QFrame(parent) {
    _pixmap.load(":/resources/skins/3ds/frame.png");
    resize(_pixmap.size());
    setFixedSize(_pixmap.size());

    _widget = new QWidget(this);

    _widget->resize(_pixmap.size());
    _widget->setFixedSize(_pixmap.size());

    // TODO - add consolewidget contents
    _topview = new TopView(_widget);
    _topview->setGeometry(161, 84, 410, 240);
    _topview->raise();

    _bottomview = new BottomView(_widget);
    _bottomview->setGeometry(203, 425, 322, 240);
    _bottomview->raise();

    _bottomview->show();

    _bottomwidget = new BottomWidget(_widget);
    _bottomwidget->setGeometry(203, 425, 322, 240);

    QSizeGrip *sizeGrip = new QSizeGrip(_widget);

    sizeGrip->setGeometry(_pixmap.size().width() - 20, _pixmap.size().height() - 20, 20, 20);
}

ConsoleWidget::~ConsoleWidget() {
    delete _topview;
    delete _bottomview;
    delete _widget;
}

void ConsoleWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.drawPixmap(0, 0, width(), height(), _pixmap);
}
