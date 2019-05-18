#ifndef EMPTYICON_H
#define EMPTYICON_H

#include <QAbstractButton>
#include <QMouseEvent>

class EmptyIcon : public QAbstractButton {
    Q_OBJECT

    public:
        explicit EmptyIcon(QWidget *parent = 0);
        ~EmptyIcon();

    protected:
        void mousePressEvent(QMouseEvent *event);
        void paintEvent(QPaintEvent *event);
};

#endif  // EMPTYICON_H
