#include <math.h>
#include <QPainter>
#include <QGridLayout>
#include <QMouseEvent>
#include <QGraphicsDropShadowEffect>

#include "gridwidget.h"
#include "emptyicon.h"
#include "gridicon.h"
#include "foldericon.h"
#include "preview.h"

QPointF GridWidget::OFFSET[6] = {QPointF(27, 11), QPointF(27, 3), QPointF(22, 6), QPointF(17, 6), QPointF(14, 6), QPointF(18, 2.5)};
int GridWidget::SPACING[6] = {14, 14, 6, 6, 4, 4};
int GridWidget::VISIBLE_ITEMS[6] = {3, 3, 5, 7, 9, 10};

QPointF GridWidget::ICON_SIZE[6] = {QPointF(70, 69), QPointF(70, 69), QPointF(48, 47), QPointF(34, 34), QPointF(28, 28), QPointF(24, 24)};
float GridWidget::EMPTY_ICON_SIZE = 1.0 / 3;
int GridWidget::INNER_ICON_SIZE[6] = {48, 48, 38, 28, 24, 20};
QPointF GridWidget::INNER_ICON_POS[6] = {QPointF(11, 10), QPointF(11, 10), QPointF(5, 5), QPointF(3, 3), QPointF(2, 2), QPointF(2, 2)};
// outer inner
QPointF GridWidget::ICON_RADIUS[6] = {QPointF(12, 4), QPointF(12, 4), QPointF(7, 3), QPointF(5, 2), QPointF(3, 2), QPointF(3, 2)};

GridWidget::GridWidget(QWidget *parent) : QFrame(parent) {
    _mouseallowed = true;
    _zoomlevel = 0;
    _screenIndex = 0;

    QGridLayout *layout = new QGridLayout;
    layout->setContentsMargins(0, 0, 0, 0);

    GridIcon *gridicon = new GridIcon(this);

    gridicon->setGameText("Kame Editor");
    gridicon->setDemoText(tr("Try interacting with this preview. Use the mouse to click and drag on various elements."));

    GridIcon *gridicon2 = new GridIcon(this);

    gridicon2->setGameText("Turtle Game");
    gridicon2->setDemoText(tr("Some buttons in this preview don't do anything, but you can still click on them to see their pressed states."));

    GridIcon *gridicon3 = new GridIcon(this);

    gridicon3->setGameText("Another Game");
    gridicon3->setDemoText(tr("This preview may not be 100% accurate. Sorry for any disappointment this may cause."));

    FolderIcon *foldericon = new FolderIcon(this);

    FolderIcon *foldericon2 = new FolderIcon(this);
    foldericon2->setIndex(2);
    foldericon2->setState(FolderIcon::State::OPEN);

    _items.append(gridicon);
    _items.append(gridicon2);
    _items.append(gridicon3);
    _items.append(foldericon);
    _items.append(foldericon2);

    layout->addWidget(gridicon, 0, 0);
    layout->addWidget(gridicon2, 0, 1);
    layout->addWidget(gridicon3, 0, 2);
    layout->addWidget(foldericon, 0, 3);
    layout->addWidget(foldericon2, 0, 4);

    for(int i = 0; i < 235; i++) {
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

    float newheight = _zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : (_zoomlevel + 1) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].y());
    float newwidth = (ITEM_COUNT / (_zoomlevel + 1)) * (SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x()) + 2 * getOffset() + SPACING[_zoomlevel];

    setGeometry(_scrollpos, 32, newwidth, BG_HEIGHT + 12);

    layout()->setContentsMargins(getOffset(), OFFSET[_zoomlevel].y() + 6, getOffset(), BG_HEIGHT + 6 - newheight - OFFSET[_zoomlevel].y());
    layout()->setSpacing(0);

    for (int i = 0; i < cols; i++) {
        for (int j = 0; j < rows; j++) {
           QWidget *item = _items[i * rows + j];
           int iconheight = _zoomlevel == 0 ? GridWidget::ICON_1X_HEIGHT : GridWidget::ICON_SIZE[_zoomlevel].y();
           item->setFixedSize(GridWidget::SPACING[_zoomlevel] + GridWidget::ICON_SIZE[_zoomlevel].x(), iconheight + GridWidget::SPACING[_zoomlevel]);
           static_cast<QGridLayout*>(layout())->addWidget(item, j, i);
        }
    }

    _scrollpos = snapPosX(progress * newwidth);

    move(_scrollpos, pos().y());
    displayArrows();

    emit zoomLevelChanged(_zoomlevel, layout()->contentsMargins());
    emit scrollPositionChanged(_scrollpos);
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

int GridWidget::screenIndex() {
    return _screenIndex;
}

void GridWidget::setScreenIndex(int value) {
    _screenIndex = value;

    updateIconSelection();
}

void GridWidget::updateIconSelection() {
    int gridunit = ICON_SIZE[_zoomlevel].x() + SPACING[_zoomlevel];
    int offset = -_scrollpos / gridunit;

    emit iconChanged(static_cast<QWidget*>(children()[offset * (_zoomlevel + 1) + _screenIndex]));
}

float GridWidget::getOffset() {
    return OFFSET[_zoomlevel].x() + SPACING[_zoomlevel] / 2.0;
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
    //TODO only draw this if drawtype is color or colortexture
    QPainter p(this);
    p.setRenderHints(QPainter::Antialiasing);

    QRectF rect = QRectF(11, 6, width() - 22 - SPACING[_zoomlevel], BG_HEIGHT);

    Preview::drawRoundedRectGlow(p, QColor("#33000000"), rect, 8.0f, 4.0f);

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

        updateIconSelection();
        displayArrows();        

        emit pageScroll(_animation->startValue().value<QPointF>(), _animation->endValue().value<QPointF>());
    }
}

void GridWidget::scrollLeft() {
    scroll(1);
}

void GridWidget::scrollRight() {
    scroll(-1);
}

void GridWidget::mousePressEvent(QMouseEvent *event) {
    if (_animation->state() != QAbstractAnimation::Running) {
        _mousestart = event->pos().x();
        _globalmousex = event->globalPos().x();
        emit updateArrows(false, false);
    } else {
        _mouseallowed = false;
    }
}

void GridWidget::mouseMoveEvent(QMouseEvent *event) {
    if (_mouseallowed) {
        float posX = std::min(0.0f, std::max(float(pos().x() + event->pos().x() - _mousestart), getMaxScroll()));
        move(posX, pos().y());

        emit scrollPositionChanged(posX);
    }
}

void GridWidget::mouseReleaseEvent(QMouseEvent *event) {
    if (_mouseallowed) {
        int posx = pos().x() + event->pos().x() - _mousestart;
        _scrollpos = snapPosX(posx);
        move(_scrollpos, pos().y());
        displayArrows();

        emit scrollPositionChanged(_scrollpos);

        if (_globalmousex == event->globalPos().x() && childAt(event->pos()) != nullptr) {
            QWidget *icon = childAt(event->pos());

            QPointF pos = icon->pos();
            bool inRange = pos.x() >= std::abs(_scrollpos) && pos.x() <= abs(_scrollpos) + GridWidget::VISIBLE_ITEMS[_zoomlevel] * (GridWidget::ICON_SIZE[_zoomlevel].x() + GridWidget::SPACING[_zoomlevel]);

            if (inRange) {
                int offset = -_scrollpos / (ICON_SIZE[_zoomlevel].x() + SPACING[_zoomlevel]);
                _screenIndex = std::max(0, layout()->indexOf(icon) - offset * (_zoomlevel + 1));

                emit iconClicked(pos, _scrollpos);
                emit iconChanged(icon);
            }
        } else {
            updateIconSelection();
        }
    }
    _mouseallowed = true;
}
