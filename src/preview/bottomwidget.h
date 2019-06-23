#ifndef BOTTOMWIDGET_H
#define BOTTOMWIDGET_H

#include <QFrame>
#include <QMouseEvent>

#include "fakebutton.h"
#include "zoomwidget.h"
#include "openclosewidget.h"
#include "arrowbutton.h"
#include "gridwidget.h"
#include "folderwidget.h"
#include "cursoroverlay.h"
#include "gametextwidget.h"

class BottomWidget : public QFrame {
    Q_OBJECT

    public:
        explicit BottomWidget(QWidget *parent = 0);
        ~BottomWidget();

        GridWidget *gridwidget();
        GridWidget *foldergrid();
        FolderBackButton *folderbackbutton();
        CursorWidget *cursor();
        OpenCloseWidget *openclosewidget();
        GameTextWidget *gametextwidget();

    public slots:
        void onFolderOpen();
        void onFolderClose();

        void setArrowDarkColor(QColor value);
        void setArrowMainColor(QColor value);
        void setArrowLightColor(QColor value);

        void setArrowBorderColor(QColor value);
        void setArrowUnpressedColor(QColor value);
        void setArrowPressedColor(QColor value);

        void updateArrowBaseColors(bool defaultValue);
        void updateArrowColors(bool defaultValue);

        void setFakeButtonDarkColor(QColor value);
        void setFakeButtonMainColor(QColor value);
        void setFakeButtonLightColor(QColor value);
        void setFakeButtonIconMainColor(QColor value);
        void setFakeButtonIconLightColor(QColor value);
        void updateFakeButtonColors(bool defaultValue);

    protected:
        virtual void mousePressEvent(QMouseEvent *event);
        virtual void mouseMoveEvent(QMouseEvent *event);

        void connectGrid();
        void disconnectGrid();
        void connectFolder();
        void disconnectFolder();

    private:
        FakeButton *_fakebutton;
        ZoomWidget *_zoomwidget;
        OpenCloseWidget *_openclosewidget;
        ArrowButton *_leftarrow;
        ArrowButton *_rightarrow;
        GridWidget *_gridwidget;
        FolderWidget *_folderwidget;
        CursorOverlay *_gridcursor;
        GameTextWidget *_gametext;
};

#endif // BOTTOMWIDGET_H
