#ifndef FOLDERICON_H
#define FOLDERICON_H

#include <QWidget>
#include <QMouseEvent>

class FolderIcon : public QWidget {
    public:
        explicit FolderIcon(QWidget *parent = 0);
        ~FolderIcon();

        static int FOLDER_SIZE[6];
        static int FOLDER_OFFSET[6];
        static int FOLDER_FONTSIZE[6];

        static const QString DEFAULT_OPEN_ICON;
        static const QString DEFAULT_CLOSE_ICON;

        enum class State {
            CLOSE,
            OPEN
        };

        State state();
        void setState(State value);

        int index();
        void setIndex(int value);

        void setFolderOpen(QPixmap image);
        void setFolderClose(QPixmap image);

    protected:
        void paintEvent(QPaintEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);

    private:
        int _index;
        QPixmap _closetexture;
        QPixmap _opentexture;
        State _state;
};

#endif // FOLDERICON_H
