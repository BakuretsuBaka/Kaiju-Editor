#include <QPainter>
#include <QGraphicsDropShadowEffect>

#include "gridicon.h"
#include "gridwidget.h"

GridIcon::GridIcon(QWidget *parent) : QAbstractButton(parent) {
    int zoomlevel = static_cast<GridWidget*>(parent)->zoomLevel();
    int iconheight = zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[zoomlevel].y();

    setFixedSize(GridWidget::ICON_SIZE[zoomlevel].x(), iconheight);
    setZoomLevel(zoomlevel);
}

GridIcon::~GridIcon() {

}

void GridIcon::setZoomLevel(int zoom) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(GridWidget::SPACING[zoom]);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);
}

void GridIcon::resizeEvent(QResizeEvent *) {
    setZoomLevel(static_cast<GridWidget*>(parent())->zoomLevel());
}

void GridIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}

void GridIcon::paintEvent(QPaintEvent *) {
    int zoomlevel = static_cast<GridWidget*>(parentWidget())->zoomLevel();
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    int offsety = 0;

    if (zoomlevel == 0) {
        offsety = GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[zoomlevel].y();
    }

    QPainterPath path;

    path.addRoundedRect(0, 0, GridWidget::ICON_SIZE[zoomlevel].x(), GridWidget::ICON_SIZE[zoomlevel].y(), GridWidget::ICON_RADIUS[zoomlevel].x(), GridWidget::ICON_RADIUS[zoomlevel].x());

    path.translate(0, offsety);

    QLinearGradient gradient = QLinearGradient(QPointF(0, offsety), QPointF(0, offsety + GridWidget::ICON_SIZE[zoomlevel].y()));
    gradient.setColorAt(1, QColor("#DADADA"));
    gradient.setColorAt(3.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(13.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(0, QColor("#F8F8F8"));

    p.setPen(QColor("#A6A6A6"));
    p.setBrush(gradient);

    p.drawPath(path);

    path = QPainterPath();

    path.addRoundedRect(GridWidget::INNER_ICON_POS[zoomlevel].x(), GridWidget::INNER_ICON_POS[zoomlevel].y(), GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::ICON_RADIUS[zoomlevel].y(), GridWidget::ICON_RADIUS[zoomlevel].y());

    path.translate(0, offsety);

    p.setPen(QColor(Qt::transparent));
    p.setBrush(QColor("#4A9A5A"));

    p.drawPath(path);
}
