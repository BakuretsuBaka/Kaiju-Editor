#include "openclosewidget.h"
#include "emptyicon.h"
#include "gridwidget.h"
#include "gridicon.h"
#include "preview.h"

OpenCloseWidget::OpenCloseWidget(QWidget *parent) : QFrame(parent) {
    _isFolder = false;
    _flexbutton = new OpenCloseButton(this);
    _leftbutton = new OpenCloseButton(this);
    _closebutton = new OpenCloseButton(this);

    _leftbutton->setGeometry(0, 0, 106, 26);
    _leftbutton->setMode(OpenCloseButton::Mode::LEFT);

    _closebutton->setGeometry(0, 0, 106, 26);
    _closebutton->setText(tr("Close"));
    _closebutton->setIsClose(true);
    _closebutton->setMode(OpenCloseButton::Mode::LEFT);

    showGrid();

    connect(_flexbutton, &QAbstractButton::clicked, this, &OpenCloseWidget::flexButtonClicked);
}

void OpenCloseWidget::flexButtonClicked() {
    if (_isFolder) {
        emit openFolder();
    }
}

void OpenCloseWidget::showFolder() {
    _isFolder = true;
    _flexbutton->setGeometry(106, 0, Preview::BOTTOM_SCREEN_WIDTH, 26);
    _flexbutton->setText(tr("Open"));
    _flexbutton->setMode(OpenCloseButton::Mode::RIGHT);

    _leftbutton->setText(tr("Settings"));

    _leftbutton->show();

    _closebutton->hide();
}

void OpenCloseWidget::showGrid() {
    _flexbutton->setGeometry(106, 0, Preview::BOTTOM_SCREEN_WIDTH, 26);
    _flexbutton->setText(tr("Start"));
    _flexbutton->setMode(OpenCloseButton::Mode::RIGHT);

    _leftbutton->hide();

    _closebutton->show();
}

void OpenCloseWidget::reset() {
    _flexbutton->setGeometry(0, 0, Preview::BOTTOM_SCREEN_WIDTH, 26);
    _flexbutton->setText(tr("Interactive Preview"));
    _flexbutton->setMode(OpenCloseButton::Mode::SINGLE);

    _leftbutton->hide();

    _closebutton->hide();
}

void OpenCloseWidget::onCursorChange(QWidget *icon) {
    _isFolder = false;
    show();
    GridWidget *grid = dynamic_cast<GridWidget*>(QObject::sender());
    if (dynamic_cast<EmptyIcon*>(icon) != nullptr) {
        reset();
        if (grid->isFolder()) {
            hide();
        }
    } else if (dynamic_cast<GridIcon*>(icon) != nullptr)
        showGrid();
    else
        showFolder();
}

OpenCloseWidget::~OpenCloseWidget() {
    delete _flexbutton;
    delete _leftbutton;
    delete _closebutton;
}
