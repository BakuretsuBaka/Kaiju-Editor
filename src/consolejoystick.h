#ifndef CONSOLEJOYSTICK_H
#define CONSOLEJOYSTICK_H

#include <QAbstractButton>
#include <QPixmap>

class ConsoleJoystick : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ConsoleJoystick(QWidget *parent = 0);

    protected:
        void paintEvent(QPaintEvent *event);
        void mouseMoveEvent(QMouseEvent *event);

    private:
        QPixmap _base;
};

#endif // CONSOLEJOYSTICK_H
