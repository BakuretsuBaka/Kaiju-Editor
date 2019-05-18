#include <QVBoxLayout>
#include <QSizeGrip>

#include "kamedockwidget.h"

KameDockWidget::KameDockWidget(QWidget *contents, QString title, QWidget *parent) : QDockWidget(title, parent) {
    setAllowedAreas(Qt::AllDockWidgetAreas);
    _contentFrame = new QFrame(this);

    QSizeGrip *sizeGrip = new QSizeGrip(_contentFrame);

    _contents = contents;

    QVBoxLayout *layout = new QVBoxLayout(_contentFrame);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    layout->addWidget(_contents);
    layout->addWidget(sizeGrip, 0, Qt::AlignRight | Qt::AlignBottom);

    // TODO - set overlay on _contents

    _contentFrame->setLayout(layout);

    setWidget(_contentFrame);
}

KameDockWidget::~KameDockWidget() {
    delete _contents;
    delete _contentFrame;
}
