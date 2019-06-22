#ifndef FAKEBUTTON_H
#define FAKEBUTTON_H

#include <QAbstractButton>

class FakeButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit FakeButton(QWidget *parent = 0);
        ~FakeButton();

        static const QColor DEFAULT_DARK_COLOR;
        static const QColor DEFAULT_MAIN_COLOR;
        static const QColor DEFAULT_LIGHT_COLOR;
        static const QColor DEFAULT_ICONMAIN_COLOR;
        static const QColor DEFAULT_ICONLIGHT_COLOR;

    public slots:
        void setMainColor(QColor value);
        void setLightColor(QColor value);
        void setIconMainColor(QColor value);
        void setIconLightColor(QColor value);
        void updateColors(bool defaultValue);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QColor _main;
        QColor _light;
        QColor _iconmain;
        QColor _iconlight;
};

#endif // FAKEBUTTON_H
