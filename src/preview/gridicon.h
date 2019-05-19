#ifndef GRIDICON_H
#define GRIDICON_H

#include <QWidget>
#include <QMouseEvent>

class GridIcon : public QWidget {
    public:
        explicit GridIcon(QWidget *parent = 0);
        ~GridIcon();

        void setZoomLevel(int zoom);

    protected:
        void paintEvent(QPaintEvent *event);
        void resizeEvent(QResizeEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);
};

#endif // GRIDICON_H
