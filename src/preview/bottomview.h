#ifndef BOTTOMVIEW_H
#define BOTTOMVIEW_H

#include <QGraphicsView>
#include <QGraphicsScene>

class BottomView : public QGraphicsView {
    Q_OBJECT

    public:
        explicit BottomView(QWidget *parent = 0);
        ~BottomView();

    private:
        QGraphicsScene *_scene;
};

#endif // BOTTOMVIEW_H
