#include "openclosewidget.h"
#include "preview.h"

OpenCloseWidget::OpenCloseWidget(QWidget *parent) : QFrame(parent) {
    _flexbutton = new OpenCloseButton(this);
    _leftbutton = new OpenCloseButton(this);
    _closebutton = new OpenCloseButton(this);

    _flexbutton->setGeometry(106, 0, Preview::BOTTOM_SCREEN_WIDTH + 2, 26);
    _flexbutton->setText(tr("Start"));
    _flexbutton->setMode(OpenCloseButton::Mode::RIGHT);

    _leftbutton->setGeometry(0, 0, 106, 26);
    _leftbutton->setText(tr("Settings"));
    _leftbutton->setMode(OpenCloseButton::Mode::LEFT);

    _leftbutton->hide();

    _closebutton->setGeometry(0, 0, 106, 26);
    _closebutton->setText(tr("Close"));
    _closebutton->setIsClose(true);
    _closebutton->setMode(OpenCloseButton::Mode::LEFT);
}

OpenCloseWidget::~OpenCloseWidget() {
    delete _flexbutton;
    delete _leftbutton;
}
