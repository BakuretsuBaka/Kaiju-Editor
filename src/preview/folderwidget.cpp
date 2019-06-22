#include <QPainter>

#include "folderwidget.h"

FolderWidget::FolderWidget(QWidget *parent) : QFrame(parent) {
    _grid = new GridWidget(this, true);
    _backbutton = new FolderBackButton(this);

    _backbutton->setGeometry(25, 0, 68, 20);

    connect(_backbutton, &QAbstractButton::clicked, this, &FolderWidget::onBackPressed);
}

FolderWidget::~FolderWidget() {
    delete _grid;
    delete _backbutton;
}

GridWidget *FolderWidget::grid() {
    return _grid;
}

FolderBackButton *FolderWidget::backbutton() {
    return _backbutton;
}

void FolderWidget::onBackPressed() {
    hide();
    emit closeFolder();
}

void FolderWidget::paintEvent(QPaintEvent *) {

}
