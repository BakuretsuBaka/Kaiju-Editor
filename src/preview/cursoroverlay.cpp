#include <math.h>

#include "cursoroverlay.h"
#include "gridwidget.h"

CursorOverlay::CursorOverlay(QWidget *parent) : QFrame(parent) {
    setAttribute(Qt::WA_TransparentForMouseEvents);
    _cursor = new CursorWidget(this);
    _cursor->setOrigin(QPointF(41, 96));
    _grid = QMargins(34, 17, 34, 19);
    _zoomlevel = 0;
}

CursorOverlay::~CursorOverlay() {
    delete _cursor;
}

void CursorOverlay::changeZoom(int zoom, QMargins bounds) {
    _zoomlevel = zoom;
    _grid = bounds;

    QSize gridunit = QSize(GridWidget::ICON_SIZE[zoom].x() + GridWidget::SPACING[zoom], GridWidget::ICON_SIZE[zoom].y() + GridWidget::SPACING[zoom]);

    int indexX = round(float(_cursor->origin().x() - _grid.left()) / gridunit.width());
    indexX = indexX % GridWidget::VISIBLE_ITEMS[zoom];
    int indexY = round(float(_cursor->origin().y() - _grid.top()) / gridunit.height());
    int col = zoom == 0 ? std::max(0, indexY - 1) : indexY;

    int nearestX = _grid.left() + (GridWidget::SPACING[zoom] / 2.0) + indexX * gridunit.width();
    int nearestY = zoom == 0 ? _grid.top() + GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[zoom].y() : _grid.top() + (GridWidget::SPACING[zoom] / 2.0) + indexY * gridunit.height();

    _cursor->setZoom(zoom);
    _cursor->setOrigin(QPointF(nearestX, nearestY));

    GridWidget *grid = dynamic_cast<GridWidget*>(QObject::sender());
    grid->setScreenIndex(indexX * (zoom + 1) + col);
}

void CursorOverlay::updatePosition(QPointF pos, int scrollpos) {
    int gridunit = GridWidget::ICON_SIZE[_zoomlevel].x() + GridWidget::SPACING[_zoomlevel];
    int posX = pos.x() - std::abs(scrollpos) + (GridWidget::SPACING[_zoomlevel] / 2.0);
    int posY = _zoomlevel == 0 ? _grid.top() + GridWidget::ICON_1X_HEIGHT - GridWidget::ICON_SIZE[_zoomlevel].y() : pos.y() + (GridWidget::SPACING[_zoomlevel] / 2.0);
    _cursor->setOrigin(QPointF(posX, posY));
}
