#ifndef CURSOROVERLAY_H
#define CURSOROVERLAY_H

#include <QFrame>

#include "cursorwidget.h"

class CursorOverlay : public QFrame {
    Q_OBJECT

    public:
        explicit CursorOverlay(QWidget *parent = 0);
        ~CursorOverlay();

        void setFolderMode(bool value);
        void resetCursorPosition();
        void restoreCursorPosition();
        CursorWidget *cursor();

    public slots:
        void changeZoom(int zoom, QMargins bounds);
        void updatePosition(QPointF pos, int scrollpos);

    private:
        CursorWidget *_cursor;
        QMargins _grid;
        int _zoomlevel;
        bool _isFolder;
        QPointF _gridPos;
};

#endif // CURSOROVERLAY_H
