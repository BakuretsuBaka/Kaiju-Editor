#include <math.h>
#include <QPainter>
#include <QMessageBox>

#include "thumbnailwidget.h"

ThumbnailWidget::ThumbnailWidget(QWidget *parent) : QAbstractButton(parent) {
    setMinimumSize(QSize(64, 64));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
}

void ThumbnailWidget::setDimensions(QSize size) {
    QSize oldsize = _dimensions;
    _dimensions = size;
    float ratio = float(size.width()) / size.height();
    setMinimumSize(64 * ratio, 64);
    if (oldsize != _dimensions) {
        _image = QImage();
    }
}

bool ThumbnailWidget::setImage(QString path) {
    QImage test(path);
    if (test.width() == _dimensions.width() && test.height() == _dimensions.height()) {
        _image = test;
        return true;
    } 
    QMessageBox msgBox(QMessageBox::Warning, tr("Incorrect Texture Image Size"), tr("The image you have selected is the wrong dimensions. Please use an image with a resolution of %1 x %2.").arg(QString::number(_dimensions.width())).arg(QString::number(_dimensions.height())), 0, this);
    msgBox.addButton(tr("OK"), QMessageBox::AcceptRole);
    msgBox.exec();
    return false;
}

QImage ThumbnailWidget::image() {
    return _image;
}

void ThumbnailWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    p.fillRect(0, 0, width(), height(), QColor("#303030"));
    
    float tilesize = 12;
    int htiles = ceil(width() / (tilesize * 2));
    int vtiles = ceil(height() / tilesize);

    for (int i = 0; i < htiles; i++) {
        for (int j = 0; j < vtiles; j++) {
            p.fillRect(i * tilesize * 2 - (j % 2) * tilesize, j * tilesize, tilesize, tilesize, QColor("#404040"));
        }
    }

    if (!_image.isNull()) {
        p.drawImage(0, 0, _image.scaledToHeight(height()));
    }

    if (underMouse()){
        p.fillRect(0, 0, width(), height(), QColor("#804A9A5A"));
    };

    p.setBrush(QColor(Qt::transparent));
    p.setPen(QColor("#DAF8E0"));
    p.drawRect(0, 0, width(), height());
}
