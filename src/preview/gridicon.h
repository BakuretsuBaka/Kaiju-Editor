#ifndef GRIDICON_H
#define GRIDICON_H

#include <QWidget>
#include <QMouseEvent>

class GridIcon : public QWidget {
    public:
        explicit GridIcon(QWidget *parent = 0);
        ~GridIcon();

        QString gametext();
        void setGameText(QString value);

        QString demotext();
        void setDemoText(QString value);

        enum class Size {
            LARGE,
            SMALL
        };

        void setTexture(GridIcon::Size size, QPixmap pixmap);
        void setIcon(QPixmap pixmap);

    protected:
        void paintEvent(QPaintEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);
        QString _gametext;
        QString _demotext;
        QPixmap _largetexture;
        QPixmap _smalltexture;
        QPixmap _icontexture;
};

#endif // GRIDICON_H
