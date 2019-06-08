#ifndef EMPTYICON_H
#define EMPTYICON_H

#include <QWidget>
#include <QMouseEvent>

class EmptyIcon : public QWidget {
    public:
        explicit EmptyIcon(QWidget *parent = 0);
        ~EmptyIcon();

        static const QColor DEFAULT_LIGHT_COLOR;
        static const QColor DEFAULT_DARK_COLOR;

        void setLightColor(QColor color);
        void setDarkColor(QColor color);
        void setTextureMode(bool value);

    protected:
        void mousePressEvent(QMouseEvent *event);
        void paintEvent(QPaintEvent *event);

    private:
        QColor _lightcolor;
        QColor _darkcolor;
        bool _isTexture;
};

#endif  // EMPTYICON_H
