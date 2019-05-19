#ifndef EMPTYICON_H
#define EMPTYICON_H

#include <QWidget>
#include <QMouseEvent>

class EmptyIcon : public QWidget {
    public:
        explicit EmptyIcon(QWidget *parent = 0);
        ~EmptyIcon();

    protected:
        void mousePressEvent(QMouseEvent *event);
        void paintEvent(QPaintEvent *event);
};

#endif  // EMPTYICON_H
