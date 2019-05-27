#ifndef OVERLAYWIDGET_H
#define OVERLAYWIDGET_H

#include <QWidget>

class OverlayWidget : public QWidget {
    public:
        explicit OverlayWidget(QWidget *parent = 0);

    protected:
        bool eventFilter(QObject *obj, QEvent *event) override;
        bool event(QEvent *event) override;
        void paintEvent(QPaintEvent *) override;

    private:
        void newParent();
};

#endif // OVERLAYWIDGET_H
