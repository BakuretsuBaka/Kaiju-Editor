#include <QPainter>
#include <QDebug>

#include "emptyicon.h"
#include "gridwidget.h"

EmptyIcon::EmptyIcon(QWidget *parent) : QWidget(parent) {
    int zoomlevel = static_cast<GridWidget*>(parent)->zoomLevel();
    int iconheight = zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[zoomlevel].y();
    setFixedSize(GridWidget::SPACING[zoomlevel] + GridWidget::ICON_SIZE[zoomlevel].x(), iconheight + GridWidget::SPACING[zoomlevel]);
}

EmptyIcon::~EmptyIcon() {

}

void EmptyIcon::mousePressEvent(QMouseEvent *event) {
    event->ignore();
}

void EmptyIcon::paintEvent(QPaintEvent *) {
    int zoomlevel = static_cast<GridWidget*>(parentWidget())->zoomLevel();
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    int spacing = GridWidget::SPACING[zoomlevel] / 2.0;
    int offsety = spacing;

    if (zoomlevel == 0) {
        offsety = GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[zoomlevel].y();
    }

    // Debugging only
    /*
    p.setPen(QColor("#FF0000"));
    p.drawRect(spacing, offsety, GridWidget::ICON_SIZE[zoomlevel].x(), GridWidget::ICON_SIZE[zoomlevel].y());
    */

    QPainterPath path;

    float emptyIconSize = GridWidget::ICON_SIZE[zoomlevel].x() * GridWidget::EMPTY_ICON_SIZE;
    int posx = (GridWidget::ICON_SIZE[zoomlevel].x() - emptyIconSize) / 2;
    int posy = (GridWidget::ICON_SIZE[zoomlevel].y() - emptyIconSize) / 2;
    float ratio = GridWidget::SPACING[zoomlevel] / GridWidget::SPACING[0];
    path.addRoundedRect(spacing + posx, offsety + posy, emptyIconSize, emptyIconSize, 4 * ratio, 4 * ratio);

    p.setPen(QColor("#33FFFFFF"));

    QLinearGradient gradient = QLinearGradient(QPointF(0, offsety + posy), QPointF(0, offsety + posy + emptyIconSize));

    QColor color1 = QColor("#03000000");

    gradient.setColorAt(0, QColor("#20000000"));
    gradient.setColorAt(0.2, color1);
    gradient.setColorAt(0.8, color1);
    gradient.setColorAt(1, QColor("#20FFFFFF"));

    p.setBrush(gradient);
    p.drawPath(path);
}
