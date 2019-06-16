#ifndef THUMBNAILWIDGET_H
#define THUMBNAILWIDGET_H

#include <QAbstractButton>

class ThumbnailWidget : public QAbstractButton {
    public:
        explicit ThumbnailWidget(QWidget *parent = 0);

        void setDimensions(QSize size);
        bool setImage(QString path);
        QImage image();
        void reset();

    protected:
        void paintEvent(QPaintEvent *event);

    private:
        QImage _image;
        QSize _dimensions;
};

#endif // THUMBNAILWIDGET_H
