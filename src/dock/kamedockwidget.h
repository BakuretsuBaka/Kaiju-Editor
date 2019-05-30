#ifndef KAMEDOCKWIDGET_H
#define KAMEDOCKWIDGET_H

#include <QDockWidget>
#include <QFrame>
#include <QSizeGrip>

#include "overlaywidget.h"

class KameDockWidget : public QDockWidget {
    Q_OBJECT

    public:
        explicit KameDockWidget(QWidget *contents, QString title, QWidget *parent = 0);
        ~KameDockWidget();

    public slots:
        void setEnabled(bool value);

    protected:
        void resizeEvent(QResizeEvent *event) override;
        void mouseMoveEvent(QMouseEvent *event) override;

    protected slots:
        void onDockLocationChanged(Qt::DockWidgetArea area);
        void onScrollBarRangeChanged(int min, int max);
        void onScrollBarValueChanged(int value);

    private:
        QFrame *_contentFrame;
        QWidget *_contents;
        OverlayWidget *_overlay;
        QSizeGrip *_sizegrip;
        void updateSizeGrip();
};

#endif // KAMEDOCKWIDGET_H
