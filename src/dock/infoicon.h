#ifndef INFOICON_H
#define INFOICON_H

#include <QAbstractButton>

class InfoIcon : public QAbstractButton {
    Q_OBJECT
    public:
        explicit InfoIcon(QWidget *parent = 0);

    protected:
        void paintEvent(QPaintEvent *event);
        void mousePressEvent(QMouseEvent *event);
};

#endif // INFOICON_H
