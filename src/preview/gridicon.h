#ifndef GRIDICON_H
#define GRIDICON_H

#include <QAbstractButton>
#include <QMouseEvent>

class GridIcon : public QAbstractButton {
    Q_OBJECT

    public:
        explicit GridIcon(QWidget *parent = 0);
        ~GridIcon();

    protected:
        void paintEvent(QPaintEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);
};

#endif // GRIDICON_H
