#include "bottomwidget.h"
#include "preview.h"

BottomWidget::BottomWidget(QWidget *parent) : QFrame(parent) {
    _fakebutton = new FakeButton(this);
    _zoomwidget = new ZoomWidget(this);

    _zoomwidget->setGeometry(Preview::BOTTOM_SCREEN_WIDTH + 2 - 51, 0, 59, 38);

    _openclosewidget = new OpenCloseWidget(this);

    _openclosewidget->setGeometry(0, 214, Preview::BOTTOM_SCREEN_WIDTH + 2, 26);
}

BottomWidget::~BottomWidget() {
    delete _fakebutton;
    delete _zoomwidget;
    delete _openclosewidget;
}
