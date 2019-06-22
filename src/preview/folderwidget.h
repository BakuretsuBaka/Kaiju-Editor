#ifndef FOLDERWIDGET_H
#define FOLDERWIDGET_H

#include <QFrame>

#include "folderbackbutton.h"
#include "gridwidget.h"

class FolderWidget : public QFrame {
    Q_OBJECT

    public:
        explicit FolderWidget(QWidget *parent = 0);
        ~FolderWidget();

        GridWidget *grid();
        FolderBackButton *backbutton();

    signals:
        void closeFolder();

    protected:
        void paintEvent(QPaintEvent *event);

    protected slots:
        void onBackPressed();

    private:
        FolderBackButton *_backbutton;
        GridWidget *_grid;
};

#endif // FOLDERWIDGET_H
