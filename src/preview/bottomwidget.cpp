#include <math.h>

#include "bottomwidget.h"
#include "preview.h"

BottomWidget::BottomWidget(QWidget *parent) : QFrame(parent) {
    _fakebutton = new FakeButton(this);
    _zoomwidget = new ZoomWidget(this);

    _zoomwidget->setGeometry(Preview::BOTTOM_SCREEN_WIDTH - 51, 0, 59, 38);

    _openclosewidget = new OpenCloseWidget(this);

    _openclosewidget->setGeometry(0, 214, Preview::BOTTOM_SCREEN_WIDTH, 26);

    _leftarrow = new ArrowButton(this);
    _leftarrow->setGeometry(0, (Preview::BOTTOM_SCREEN_HEIGHT - 70.0) / 2, _leftarrow->boundingRect().width(), _leftarrow->boundingRect().height());

    _rightarrow = new ArrowButton(this);
    _rightarrow->setDirection(ArrowButton::Direction::RIGHT);
    _rightarrow->setGeometry(Preview::BOTTOM_SCREEN_WIDTH - _rightarrow->boundingRect().width() / 4, (Preview::BOTTOM_SCREEN_HEIGHT - 70.0) / 2, _rightarrow->boundingRect().width(), _rightarrow->boundingRect().height());
}

BottomWidget::~BottomWidget() {
    delete _fakebutton;
    delete _zoomwidget;
    delete _openclosewidget;
    delete _leftarrow;
    delete _rightarrow;
}
