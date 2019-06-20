#include <QPainter>

#include "gridicon.h"
#include "gridwidget.h"
#include "preview.h"

GridIcon::GridIcon(QWidget *parent) : QWidget(parent) {
    int zoomlevel = static_cast<GridWidget*>(parent)->zoomLevel();
    int iconheight = zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[zoomlevel].y();

    setFixedSize(GridWidget::SPACING[zoomlevel] + GridWidget::ICON_SIZE[zoomlevel].x(), iconheight + GridWidget::SPACING[zoomlevel]);
}

GridIcon::~GridIcon() {

}

QString GridIcon::gametext() {
    return _gametext;
}

void GridIcon::setGameText(QString value) {
    _gametext = value;
}

QString GridIcon::demotext() {
    return _demotext;
}

void GridIcon::setDemoText(QString value) {
    _demotext = value;
}

void GridIcon::setIcon(QPixmap pixmap) {
    _icontexture = pixmap;
}

void GridIcon::setTexture(Size size, QPixmap pixmap) {
    QPainter p;
    switch(size) {
        case Size::LARGE:
            if (!pixmap.isNull()) {
                _largetexture = QPixmap(72, 72);
                _largetexture.fill(Qt::transparent);
                p.begin(&_largetexture);
                p.drawPixmap(QRectF(36, 0, 36, 72), pixmap, QRectF(0, 0, 36, 72));
                p.translate(36, 0);
                p.scale(-1, 1);
                p.drawPixmap(QRectF(0, 0, 36, 72), pixmap, QRectF(0, 0, 36, 72));
                p.end();
            } else {
                _largetexture = pixmap;
            }
            break;
        case Size::SMALL:
            if (!pixmap.isNull()) {
                _smalltexture = QPixmap(50, 50);
                _smalltexture.fill(Qt::transparent);
                p.begin(&_smalltexture);
                p.drawPixmap(QRectF(25, 0, 25, 50), pixmap, QRectF(0, 0, 25, 50));
                p.translate(25, 0);
                p.scale(-1, 1);
                p.drawPixmap(QRectF(0, 0, 25, 50), pixmap, QRectF(0, 0, 25, 50));
                p.end();
            } else {
                _smalltexture = pixmap;
            }
            break;
    }
    update();
}

void GridIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}

void GridIcon::paintEvent(QPaintEvent *) {
    int zoomlevel = static_cast<GridWidget*>(parentWidget())->zoomLevel();
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    int spacing = GridWidget::SPACING[zoomlevel] / 2.0;
    int offsety = spacing;

    if (zoomlevel == 0) {
        offsety = GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[zoomlevel].y();
    }

    Preview::drawRoundedRectShadow(p, QColor("#55000000"), QRect(spacing - spacing / 2.0, offsety + 1 - spacing / 2, GridWidget::ICON_SIZE[zoomlevel].x() + spacing, GridWidget::ICON_SIZE[zoomlevel].y() + spacing), GridWidget::ICON_RADIUS[zoomlevel].x(), GridWidget::SPACING[zoomlevel] / 2.0);

    QPainterPath path;

    path.addRoundedRect(spacing, offsety, GridWidget::ICON_SIZE[zoomlevel].x(), GridWidget::ICON_SIZE[zoomlevel].y(), GridWidget::ICON_RADIUS[zoomlevel].x(), GridWidget::ICON_RADIUS[zoomlevel].x());

    if ((_largetexture.isNull() && zoomlevel < 2) || (_smalltexture.isNull() && zoomlevel > 1)) {
        QLinearGradient gradient = QLinearGradient(QPointF(0, offsety), QPointF(0, offsety + GridWidget::ICON_SIZE[zoomlevel].y()));
        gradient.setColorAt(1, QColor("#DADADA"));
        gradient.setColorAt(3.0 / 16, QColor("#F6F6F6"));
        gradient.setColorAt(13.0 / 16, QColor("#F6F6F6"));
        gradient.setColorAt(0, QColor("#F8F8F8"));

        p.setPen(QColor("#A6A6A6"));
        p.setBrush(gradient);

        p.drawPath(path);
    } else {
        p.setClipPath(path);

        float scale = 1;
        if (zoomlevel > 1) {
            scale = GridWidget::ICON_SIZE[zoomlevel].x() / 50.0;
            p.drawPixmap(QRectF(spacing, offsety, 50 * scale, 50 * scale), _smalltexture, QRectF(0, 0, 50, 50));
        } else {
            scale = GridWidget::ICON_SIZE[zoomlevel].x() / 72.0;
            p.drawPixmap(QRectF(spacing, offsety, 72 * scale, 72 * scale), _largetexture, QRectF(0, 0, 72, 72));
        }

        p.setClipping(false);
    }

    path = QPainterPath();

    path.addRoundedRect(GridWidget::INNER_ICON_POS[zoomlevel].x() + spacing, GridWidget::INNER_ICON_POS[zoomlevel].y() + offsety, GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::ICON_RADIUS[zoomlevel].y(), GridWidget::ICON_RADIUS[zoomlevel].y());

    if (_icontexture.isNull()) {
        p.setPen(QColor(Qt::transparent));
        p.setBrush(QColor("#4A9A5A"));

        p.drawPath(path);
    } else {
        p.setClipPath(path);
        p.drawPixmap(GridWidget::INNER_ICON_POS[zoomlevel].x() + spacing, GridWidget::INNER_ICON_POS[zoomlevel].y() + offsety, _icontexture.scaled(GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::INNER_ICON_SIZE[zoomlevel]));
    }
}
