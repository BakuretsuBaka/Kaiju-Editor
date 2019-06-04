#ifndef ABOUTWIDGET_H
#define ABOUTWIDGET_H

#include <QFrame>

class AboutWidget : public QFrame {
    public:
        AboutWidget(QWidget *parent = 0);

    protected:
        void resizeEvent(QResizeEvent *event);

    private:
        QLabel *creditsContent;
};

#endif // ABOUTWIDGET_H
