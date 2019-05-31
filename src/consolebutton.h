#ifndef CONSOLEBUTTON_H
#define CONSOLEWIDGET_H

#include <QAbstractButton>
#include <QPixmap>
#include <QImage>

class ConsoleButton : public QAbstractButton {
    Q_OBJECT
    public:
        explicit ConsoleButton(QWidget *parent = 0);

        void setIcon(QString path);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QPixmap _normal;
        QPixmap _pressed;
        QPixmap _icon;
        QImage _iconon;
        QImage _iconoff;
};

#endif // CONSOLEBUTTON_H
