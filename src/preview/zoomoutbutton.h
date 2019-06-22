#ifndef ZOOMOUTBUTTON_H
#define ZOOMOUTBUTTON_H

#include <QAbstractButton>

class ZoomOutButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit ZoomOutButton(QWidget *parent = 0);
        ~ZoomOutButton();

    public slots:
        void setMainColor(QColor value);
        void setLightColor(QColor value);
        void setIconMainColor(QColor value);
        void setIconLightColor(QColor value);

    protected:
        void paintEvent(QPaintEvent *event);

        QColor _main;
        QColor _light;
        QColor _iconmain;
        QColor _iconlight;
};

#endif // ZOOMOUTBUTTON_H
