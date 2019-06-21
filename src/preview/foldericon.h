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

        static const QColor DEFAULT_FOLDER_DARK;
        static const QColor DEFAULT_FOLDER_MAIN;
        static const QColor DEFAULT_FOLDER_LIGHT;
        static const QColor DEFAULT_FOLDER_SHADOW;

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

    public slots:
        void setFolderDarkColor(QColor value);
        void setFolderMainColor(QColor value);
        void setFolderLightColor(QColor value);
        void setFolderShadowColor(QColor value);
        void updateFolderColors(bool defaultValue);

        void setFileDarkColor(QColor value);
        void setFileMainColor(QColor value);
        void setFileLightColor(QColor value);
        void setFileShadowColor(QColor value);
        void updateFileColors(bool defaultValue);

    protected:
        void paintEvent(QPaintEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);

    private:
        int _index;
        QPixmap _closetexture;
        QPixmap _opentexture;
        State _state;

        QColor _folderdark;
        QColor _foldermain;
        QColor _folderlight;
        QColor _foldershadow;

        QColor _filedark;
        QColor _filemain;
        QColor _filelight;
        QColor _fileshadow;
};

#endif // FOLDERICON_H
