#ifndef BOTTOMWIDGET_H
#define BOTTOMWIDGET_H

#include <QFrame>

class BottomWidget : public QFrame {
    Q_OBJECT

    public:
        explicit BottomWidget(QWidget *parent = 0);
        ~BottomWidget();

};

#endif // BOTTOMWIDGET_H
