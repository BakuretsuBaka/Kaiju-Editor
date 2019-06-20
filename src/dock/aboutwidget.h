#ifndef ABOUTWIDGET_H
#define ABOUTWIDGET_H

#include <QFrame>
#include "icons/logo.h"

class AboutWidget : public QFrame {
    public:
        AboutWidget(QWidget *parent = 0);
        ~AboutWidget();

    protected:
        void resizeEvent(QResizeEvent *event);
        void paintEvent(QPaintEvent *event);

    private:
        QLabel *_creditsContent;
        Logo *_logo;
};

#endif // ABOUTWIDGET_H
