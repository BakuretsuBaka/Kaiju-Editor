#ifndef ZOOMWIDGET_H
#define ZOOMWIDGET_H

#include <QWidget>

#include "zoominbutton.h"
#include "zoomoutbutton.h"

class ZoomWidget : public QWidget {
    Q_OBJECT

    public:
        explicit ZoomWidget(QWidget *parent = 0);
        ~ZoomWidget();

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        ZoomInButton *_zoominbutton;
        ZoomOutButton *_zoomoutbutton;
};

#endif // ZOOMWIDGET_H
