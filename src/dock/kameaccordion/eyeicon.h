#ifndef EYEICON_H
#define EYEICON_H

#include <QAbstractButton>

class EyeIcon : public QAbstractButton {
    Q_OBJECT
    public:
        explicit EyeIcon(QWidget *parent = 0);

    protected:
        void paintEvent(QPaintEvent *event);
};

#endif // EYEICON_H
