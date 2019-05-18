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

    signals:
        void pressedTimer();

    public slots:
        void updateVisibility(bool showLeft, bool showRight);

    protected:
        void paintEvent(QPaintEvent *event);
        void timerEvent(QTimerEvent *event);

    private:
        ArrowButton::Direction _direction;
        int _timerid;
        void startDragTimer();
        void stopDragTimer();
};

#endif // ARROWBUTTON_H
