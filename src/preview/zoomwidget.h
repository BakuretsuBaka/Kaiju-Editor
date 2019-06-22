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
        void setDarkColor(QColor value);
        void setMainColor(QColor value);
        void setLightColor(QColor value);
        void setIconMainColor(QColor value);
        void setIconLightColor(QColor value);
        void updateColors(bool defaultValue);

    protected:
        void paintEvent(QPaintEvent *event);

    protected slots:
        void slot_zoomInClicked();
        void slot_zoomOutClicked();

    private:
        ZoomInButton *_zoominbutton;
        ZoomOutButton *_zoomoutbutton;
        int _minzoomlevel;

        QColor _dark;
        QColor _main;
        QColor _light;
};

#endif // ZOOMWIDGET_H
