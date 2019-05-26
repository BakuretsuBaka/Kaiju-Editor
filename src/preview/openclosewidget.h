#ifndef OPENCLOSEWIDGET_H
#define OPENCLOSEWIDGET_H

#include <QFrame>

#include "openclosebutton.h"

class OpenCloseWidget : public QFrame {
    Q_OBJECT

    public:
        explicit OpenCloseWidget(QWidget *parent = 0);
        ~OpenCloseWidget();

        void showFolder();
        void showGrid();
        void reset();

    signals:
        void openFolder();

    public slots:
        void onCursorChange(QWidget *icon);
        void flexButtonClicked();

    private:
        OpenCloseButton *_flexbutton;
        OpenCloseButton *_leftbutton;
        OpenCloseButton *_closebutton;
        bool _isFolder;
};

#endif // OPENCLOSEWIDGET_H
