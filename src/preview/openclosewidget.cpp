#include "openclosewidget.h"
#include "preview.h"

OpenCloseWidget::OpenCloseWidget(QWidget *parent) : QFrame(parent) {
    _flexbutton = new OpenButton(this);
    _leftbutton = new OpenButton(this);
    _closebutton = new OpenButton(this);

    _flexbutton->setGeometry(106, 0, Preview::BOTTOM_SCREEN_WIDTH + 2, 26);
    _flexbutton->setText(tr("Start"));
    _flexbutton->setMode(OpenButton::Mode::RIGHT);

    _leftbutton->setGeometry(0, 0, 106, 26);
    _leftbutton->setText(tr("Settings"));
    _leftbutton->setMode(OpenButton::Mode::LEFT);

    _leftbutton->hide();

    _closebutton->setGeometry(0, 0, 106, 26);
    _closebutton->setText(tr("Close"));
    _closebutton->setIsClose(true);
    _closebutton->setMode(OpenButton::Mode::LEFT);
}

OpenCloseWidget::~OpenCloseWidget() {
    delete _flexbutton;
    delete _leftbutton;
}
