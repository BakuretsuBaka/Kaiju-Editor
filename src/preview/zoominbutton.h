#ifndef ZOOMINBUTTON_H
#define ZOOMINBUTTON_H

#include <QAbstractButton>

class ZoomInButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit ZoomInButton(QWidget *parent = 0);
        ~ZoomInButton();

    protected:
        void paintEvent(QPaintEvent *event);
};

#endif // ZOOMINBUTTON_H
