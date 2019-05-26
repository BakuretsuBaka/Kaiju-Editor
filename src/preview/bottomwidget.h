#ifndef BOTTOMWIDGET_H
#define BOTTOMWIDGET_H

#include <QFrame>
#include <QMouseEvent>

#include "fakebutton.h"
#include "zoomwidget.h"
#include "openclosewidget.h"
#include "arrowbutton.h"
#include "gridwidget.h"
#include "cursoroverlay.h"
#include "gametextwidget.h"

class BottomWidget : public QFrame {
    Q_OBJECT

    public:
        explicit BottomWidget(QWidget *parent = 0);
        ~BottomWidget();

        GridWidget *gridwidget();

    protected:
        virtual void mousePressEvent(QMouseEvent *event);
        virtual void mouseMoveEvent(QMouseEvent *event);

    private:
        FakeButton *_fakebutton;
        ZoomWidget *_zoomwidget;
        OpenCloseWidget *_openclosewidget;
        ArrowButton *_leftarrow;
        ArrowButton *_rightarrow;
        GridWidget *_gridwidget;
        CursorOverlay *_gridcursor;
        GameTextWidget *_gametext;
};

#endif // BOTTOMWIDGET_H
