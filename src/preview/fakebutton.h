#ifndef FAKEBUTTON_H
#define FAKEBUTTON_H

#include <QAbstractButton>

class FakeButton : public QAbstractButton {
    Q_OBJECT

    public:
        explicit FakeButton(QWidget *parent = 0);
        ~FakeButton();

    protected:
        void paintEvent(QPaintEvent *event);
};

#endif // FAKEBUTTON_H
