#ifndef OPENBUTTON_H
#define OPENBUTTON_H

#include <QAbstractButton>

class OpenButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit OpenButton(QWidget *parent = 0);
        ~OpenButton();

        enum class Mode {
            SINGLE,
            LEFT,
            RIGHT
        };

        OpenButton::Mode mode();
        void setMode(OpenButton::Mode mode);

        QString text();
        void setText(QString value);

        bool isClose();
        void setIsClose(bool value);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        OpenButton::Mode _mode;
        QString _text;
        bool _isclose;
};

#endif // OPENBUTTON_H
