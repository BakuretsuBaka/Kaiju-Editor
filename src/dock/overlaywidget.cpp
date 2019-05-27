#include <QPainter>
#include <QEvent>
#include <QResizeEvent>

#include "overlaywidget.h"

OverlayWidget::OverlayWidget(QWidget *parent) : QWidget(parent) {
   setAttribute(Qt::WA_NoSystemBackground); 
   newParent();
}

bool OverlayWidget::eventFilter(QObject *obj, QEvent *event) {
    if (obj == parent()) {
        if (event->type() == QEvent::Resize) {
            resize(static_cast<QResizeEvent*>(event)->size());
        } else if (event->type() == QEvent::ChildAdded) {
            raise();
        }
    }
    return QWidget::eventFilter(obj, event);
}

bool OverlayWidget::event(QEvent *event) {
    if (event->type() == QEvent::ParentAboutToChange) {
        if (parent()) parent()->removeEventFilter(this);
    }
    else if (event->type() == QEvent::ParentChange)
        newParent();
    return QWidget::event(event);
}

void OverlayWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.fillRect(rect(), QColor("#D8292F33"));
}

void OverlayWidget::newParent() {
    if (!parent()) return;
    parent()->installEventFilter(this);
    raise();
}
