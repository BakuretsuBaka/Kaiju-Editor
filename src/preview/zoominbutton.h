#ifndef ZOOMINBUTTON_H
#define ZOOMINBUTTON_H

#include <QAbstractButton>

class ZoomInButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit ZoomInButton(QWidget *parent = 0);
        ~ZoomInButton();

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

#endif // ZOOMINBUTTON_H
