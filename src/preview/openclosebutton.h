#ifndef OPENCLOSEBUTTON_H
#define OPENCLOSEBUTTON_H

#include <QAbstractButton>

class OpenCloseButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit OpenCloseButton(QWidget *parent = 0);
        ~OpenCloseButton();

        enum class Mode {
            SINGLE,
            LEFT,
            RIGHT
        };

        OpenCloseButton::Mode mode();
        void setMode(OpenCloseButton::Mode mode);

        QString text();
        void setText(QString value);

        bool isClose();
        void setIsClose(bool value);

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        OpenCloseButton::Mode _mode;
        QString _text;
        bool _isclose;
};

#endif // OPENCLOSEBUTTON_H
