#ifndef FOLDERBACKBUTTON_H
#define FOLDERBACKBUTTON_H

#include <QAbstractButton>

class FolderBackButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit FolderBackButton(QWidget *parent = 0);
        ~FolderBackButton();

    protected:
        void paintEvent(QPaintEvent *event);
};

#endif // FOLDERBACKBUTTON_H
