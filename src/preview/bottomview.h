#ifndef BOTTOMVIEW_H
#define BOTTOMVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPropertyAnimation>

class BottomView : public QGraphicsView {
    Q_OBJECT
    Q_PROPERTY(int scrollpos READ scrollpos WRITE setScrollPos);

    static const QColor DEFAULT_MAIN;
    static const QColor DEFAULT_DARK;

    public:
        explicit BottomView(QWidget *parent = 0);
        ~BottomView();

        enum class DrawType {
            NONE,
            COLOR,
            TEXTURE
        };

        enum class FrameType {
            SINGLE,
            FASTSCROLL,
            SLOWSCROLL,
            PAGESCROLL,
            BOUNCESCROLL
        };

        DrawType drawtype();
        void setDrawType(DrawType type);

        FrameType frametype();
        void setFrameType(FrameType type);

        int scrollpos();
        void setScrollPos(int value);

        void setTexture(QPixmap image);

        static int PAGE_SIZE[6];

    public slots:
        void onScrollPositionChange(int pos);
        void onPageScroll(QPointF start, QPointF end);
        void onZoomLevelChanged(int zoom, QMargins bounds);
        void setMainColor(QColor color);
        void setDarkColor(QColor color);

    protected:
        void drawBackground(QPainter *p, const QRectF &rect);

    private:
        QGraphicsScene *_scene;
        QPixmap _texture;
        QPropertyAnimation *_animation;
        int calculatePageScroll();
        int _scrollpos;
        int _zoomlevel;
        DrawType _drawtype;
        FrameType _frametype;
        QColor _maincolor;
        QColor _darkcolor;
};

#endif // BOTTOMVIEW_H
