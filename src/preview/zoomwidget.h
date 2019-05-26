#ifndef ZOOMWIDGET_H
#define ZOOMWIDGET_H

#include <QWidget>

#include "zoominbutton.h"
#include "zoomoutbutton.h"

class ZoomWidget : public QWidget {
    Q_OBJECT

    public:
        explicit ZoomWidget(QWidget *parent = 0);
        ~ZoomWidget();

        void setMinZoomLevel(int value);

    signals:
        void zoomInClicked();
        void zoomOutClicked();

    public slots:
        void updateZoomLevel(int zoom);

    protected:
        void paintEvent(QPaintEvent *event);

    protected slots:
        void slot_zoomInClicked();
        void slot_zoomOutClicked();

    private:
        ZoomInButton *_zoominbutton;
        ZoomOutButton *_zoomoutbutton;
        int _minzoomlevel;
};

#endif // ZOOMWIDGET_H
