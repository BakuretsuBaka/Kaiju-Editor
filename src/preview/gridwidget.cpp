#include <math.h>
#include <QPainter>
#include <QGridLayout>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

#include "gridwidget.h"
#include "gridicon.h"

QPointF GridWidget::OFFSET[6] = {QPointF(28, 11), QPointF(28, 9), QPointF(23, 9), QPointF(22, 9), QPointF(15, 7), QPointF(19, 3.5)};
int GridWidget::SPACING[6] = {12, 12, 4, 3, 2, 2};
int GridWidget::VISIBLE_ITEMS[6] = {3, 3, 5, 7, 9, 10};

QPointF GridWidget::ICON_SIZE[6] = {QPointF(72, 71), QPointF(72, 71), QPointF(50, 49), QPointF(36, 36), QPointF(30, 30), QPointF(26, 26)};
float GridWidget::EMPTY_ICON_SIZE = 1.0 / 3;
int GridWidget::INNER_ICON_SIZE[6] = {48, 48, 38, 28, 24, 20};
QPointF GridWidget::INNER_ICON_POS[6] = {QPointF(12, 11), QPointF(12, 11), QPointF(6, 6), QPointF(4, 4), QPointF(3, 3), QPointF(3, 3)};
// outer inner
QPointF GridWidget::ICON_RADIUS[6] = {QPointF(12, 4), QPointF(12, 4), QPointF(7, 3), QPointF(5, 2), QPointF(3, 2), QPointF(3, 2)};

GridWidget::GridWidget(QWidget *parent) : QFrame(parent) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(6);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);

    _zoomlevel = 0;

    QGridLayout *layout = new QGridLayout;
    layout->setContentsMargins(0, 0, 0, 0);

    GridIcon *gridicon = new GridIcon(this);
    GridIcon *gridicon2 = new GridIcon(this);
    GridIcon *gridicon3 = new GridIcon(this);
    _items.append(gridicon);
    _items.append(gridicon2);
    _items.append(gridicon3);

    layout->addWidget(gridicon3, 0, 2);
    layout->addWidget(gridicon2, 0, 1);
    layout->addWidget(gridicon, 0, 0);

    for(int i = 0; i < 237; i++) {
        EmptyIcon *emptyicon = new EmptyIcon(this);
        _items.append(emptyicon);

        layout->addWidget(emptyicon, 0, i + 3);
    }

    _scrollpos = 0;

    setLayout(layout);
    updateZoomLevel();

    _animation = new QPropertyAnimation(this, "pos");
    _animation->setDuration(200);
}

GridWidget::~GridWidget() {
    while (!_items.isEmpty()) {
        delete _items.takeFirst();
    }
    delete _animation;
}

void GridWidget::updateZoomLevel() {
    int rows = _zoomlevel + 1;
    int cols = ITEM_COUNT / (rows);

    float progress = float(_scrollpos) / width();

    float newheight = _zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : (_zoomlevel + 1) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].y()) - SPACING[_zoomlevel];
    float newwidth = (ITEM_COUNT / (_zoomlevel + 1)) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x()) + 2 * getOffset();

    setGeometry(_scrollpos, 38, newwidth, BG_HEIGHT);
    layout()->setContentsMargins(getOffset(), OFFSET[_zoomlevel].y(), getOffset(), BG_HEIGHT - newheight - OFFSET[_zoomlevel].y());
    layout()->setSpacing(SPACING[_zoomlevel]);

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
           QAbstractButton *item = _items[i * rows + j];
           int iconheight = _zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[_zoomlevel].y();
           item->setFixedSize(GridWidget::ICON_SIZE[_zoomlevel].x(), iconheight);
           static_cast<QGridLayout*>(layout())->addWidget(item, j, i);
        }
    }

    _scrollpos = snapPosX(progress * newwidth);

    move(_scrollpos, pos().y());
    displayArrows();

    emit zoomLevelChanged(_zoomlevel);
}

void GridWidget::zoomOut() {
    setZoomLevel(std::max(0, _zoomlevel - 1));
}

void GridWidget::zoomIn() {
    setZoomLevel(std::min(5, _zoomlevel + 1));
}

void GridWidget::setZoomLevel(int zoom) {
    _zoomlevel = zoom;

    updateZoomLevel();
}

int GridWidget::zoomLevel() {
    return _zoomlevel;
}

float GridWidget::getOffset() {
    return OFFSET[_zoomlevel].x() + SPACING[_zoomlevel];
}

float GridWidget::getMaxScroll() {
    return -(ITEM_COUNT / (_zoomlevel + 1) - VISIBLE_ITEMS[_zoomlevel]) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x());
}

void GridWidget::displayArrows() {
    if (_scrollpos >= 0) {
        emit updateArrows(false, true);
    } else if (_scrollpos <= getMaxScroll()) {
        emit updateArrows(true, false);
    } else {
        emit updateArrows(true, true);
    }
}

void GridWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing);

    QRectF rect = QRectF(11, 0, width() - 22 - SPACING[_zoomlevel], BG_HEIGHT);

    QPainterPath path;
    path.addRoundedRect(rect, 8, 8);

    p.setPen(QColor("#ECEAE6"));
    p.setBrush(QColor("#DFDBD7"));
    p.drawPath(path);
}

int GridWidget::snapPosX(int x) {
    int posx = round(x / (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x())) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x());
    return std::min(0.0f, std::max(float(posx), getMaxScroll()));
}

void GridWidget::scroll(int direction) {
    if (_animation->state() != QAbstractAnimation::Running) {
        _animation->setStartValue(QPointF(_scrollpos, pos().y()));
        _scrollpos = std::min(0.0f, std::max(float(_scrollpos + direction * VISIBLE_ITEMS[_zoomlevel] * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x())), getMaxScroll()));

        _animation->setEndValue(QPointF(_scrollpos, pos().y()));
        _animation->start();

        displayArrows();        
    }
}

void GridWidget::scrollLeft() {
    scroll(1);
}

void GridWidget::scrollRight() {
    scroll(-1);
}

void GridWidget::mousePressEvent(QMouseEvent *event) {
    _mousestart = event->pos().x();
    emit updateArrows(false, false);
}

void GridWidget::mouseMoveEvent(QMouseEvent *event) {
    move(std::min(0.0f, std::max(float(pos().x() + event->pos().x() - _mousestart), getMaxScroll())), pos().y());
}

void GridWidget::mouseReleaseEvent(QMouseEvent *event) {
    int posx = pos().x() + event->pos().x() - _mousestart;
    _scrollpos = snapPosX(posx);
    move(_scrollpos, pos().y());
    displayArrows();
}
