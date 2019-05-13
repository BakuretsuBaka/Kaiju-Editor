#ifndef ZOOMOUTBUTTON_H
#define ZOOMOUTBUTTON_H

#include <QAbstractButton>

class ZoomOutButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit ZoomOutButton(QWidget *parent = 0);
        ~ZoomOutButton();

    protected:
        void paintEvent(QPaintEvent *event);
};

#endif // ZOOMOUTBUTTON_H
