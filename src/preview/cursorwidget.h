#ifndef CURSORWIDGET_H
#define CURSORWIDGET_H

#include <QAbstractButton>
#include <QParallelAnimationGroup>

class CursorWidget : public QAbstractButton {
    Q_OBJECT
    Q_PROPERTY(float scale READ scale WRITE setScale)
    Q_PROPERTY(QColor color READ color WRITE setColor)
    Q_PROPERTY(QColor outline READ outline WRITE setOutline)

    public:
        explicit CursorWidget(QWidget *parent = 0);
        ~CursorWidget();

        float scale();
        void setScale(float value);
        QColor color();
        void setColor(QColor value);
        QColor outline();
        void setOutline(QColor value);
        void setOrigin(QPointF origin);
        QPointF origin();
        void setZoom(int zoom);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        void updateAnimationPosition();
        QParallelAnimationGroup *_animation;
        float _scale;
        int _zoom;
        QPointF _origin;
        QColor _color;
        QColor _outline;
        static float MAX_SCALE;
        static int DURATION;
};

#endif // CURSORWIDGET_H
