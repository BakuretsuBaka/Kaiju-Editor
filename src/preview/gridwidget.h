#ifndef GRIDWIDGET_H
#define GRIDWIDGET_H

#include <QFrame>
#include <QPropertyAnimation>

#include "emptyicon.h"

class GridWidget : public QFrame {
    Q_OBJECT

    public:
        explicit GridWidget(QWidget *parent = 0);
        ~GridWidget();

    signals:
        void updateArrows(bool showLeft, bool showRight);

    public slots:
        void scrollLeft();
        void scrollRight();

    protected:
        virtual void mousePressEvent(QMouseEvent *event);
        virtual void mouseMoveEvent(QMouseEvent *event);
        virtual void mouseReleaseEvent(QMouseEvent *event);
        void displayArrows();

    private:
        QList<QAbstractButton *> _items;
        QPropertyAnimation *_animation;
        int _scrollpos;
        int _mousestart;
        int _mousex;
        void scroll(int direction);
};

#endif // GRIDWIDGET_H
