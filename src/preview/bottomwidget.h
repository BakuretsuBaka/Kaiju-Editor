#ifndef BOTTOMWIDGET_H
#define BOTTOMWIDGET_H

#include <QFrame>

#include "fakebutton.h"
#include "zoomwidget.h"
#include "openclosewidget.h"

class BottomWidget : public QFrame {
    Q_OBJECT

    public:
        explicit BottomWidget(QWidget *parent = 0);
        ~BottomWidget();

    private:
        FakeButton *_fakebutton;
        ZoomWidget *_zoomwidget;
        OpenCloseWidget *_openclosewidget;
};

#endif // BOTTOMWIDGET_H
