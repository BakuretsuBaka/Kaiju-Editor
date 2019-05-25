#include <QPainter>
#include <QGraphicsDropShadowEffect>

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

    QLinearGradient gradient = QLinearGradient(QPointF(0, offsety), QPointF(0, offsety + GridWidget::ICON_SIZE[zoomlevel].y()));
    gradient.setColorAt(1, QColor("#DADADA"));
    gradient.setColorAt(3.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(13.0 / 16, QColor("#F6F6F6"));
    gradient.setColorAt(0, QColor("#F8F8F8"));

    p.setPen(QColor("#A6A6A6"));
    p.setBrush(gradient);

    p.drawPath(path);

    path = QPainterPath();

    path.addRoundedRect(GridWidget::INNER_ICON_POS[zoomlevel].x() + spacing, GridWidget::INNER_ICON_POS[zoomlevel].y() + offsety, GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::INNER_ICON_SIZE[zoomlevel], GridWidget::ICON_RADIUS[zoomlevel].y(), GridWidget::ICON_RADIUS[zoomlevel].y());

    p.setPen(QColor(Qt::transparent));
    p.setBrush(QColor("#4A9A5A"));

    p.drawPath(path);
}
