#ifndef ARROWBUTTON_H
#define ARROWBUTTON_H

#include <QAbstractButton>

class ArrowButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit ArrowButton(QWidget *parent = 0);
        ~ArrowButton();

        enum class Direction {
            LEFT,
            RIGHT
        };

        QRect boundingRect();

        ArrowButton::Direction direction();
        void setDirection(ArrowButton::Direction direction);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        ArrowButton::Direction _direction;
};

#endif // ARROWBUTTON_H
