#ifndef OPENCLOSEWIDGET_H
#define OPENCLOSEWIDGET_H

#include <QFrame>

#include "openbutton.h"

class OpenCloseWidget : public QFrame {
    Q_OBJECT

    public:
        explicit OpenCloseWidget(QWidget *parent = 0);
        ~OpenCloseWidget();

    private:
        OpenButton *_flexbutton;
        OpenButton *_leftbutton;
        OpenButton *_closebutton;
};

#endif // OPENCLOSEWIDGET_H
