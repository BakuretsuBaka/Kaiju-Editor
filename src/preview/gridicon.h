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

    protected:
        void paintEvent(QPaintEvent *event);
        virtual void mousePressEvent(QMouseEvent *event);
        QString _gametext;
        QString _demotext;
};

#endif // GRIDICON_H
