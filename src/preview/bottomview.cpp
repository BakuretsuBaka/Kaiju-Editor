#include <math.h>
#include <QGraphicsPixmapItem>
#include <QGraphicsDropShadowEffect>
#include <QDebug>

#include "bottomview.h"
#include "gridwidget.h"
#include "preview.h"

class Texture : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    Texture(const QPixmap &pix) : QObject(), QGraphicsPixmapItem(pix) {
        setCacheMode(DeviceCoordinateCache);
    }
};

int BottomView::PAGE_SIZE[6] = {1, 1, 2, 3, 3, 3};

BottomView::BottomView(QWidget *parent) : QGraphicsView(parent) {
    _scrollpos = 0;
    _zoomlevel = 0;
    _drawtype = DrawType::NONE;
    _frametype = FrameType::SINGLE;
    _scene = new QGraphicsScene(parent);
    _scene->setSceneRect(0, 0, Preview::BOTTOM_SCREEN_WIDTH, Preview::BOTTOM_SCREEN_HEIGHT);

    setScene(_scene);

    setStyleSheet("border: 0");

    // set plain color
    setBackgroundBrush(QBrush(QColor("#DFDFE7"), Qt::SolidPattern));

    QPixmap iconimage(":/resources/preview/bottom-icons.png");
    Texture *icontexture = new Texture(iconimage);

    _scene->addItem(icontexture);
    icontexture->setPos(62, 0);

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setEnabled(false);

    _animation = new QPropertyAnimation(this, "scrollpos");
    _animation->setDuration(200);
}

BottomView::DrawType BottomView::drawtype() {
    return _drawtype;
}

void BottomView::setDrawType(DrawType type) {
    _drawtype = type;
}

BottomView::FrameType BottomView::frametype() {
    return _frametype;
}

void BottomView::setFrameType(FrameType type) {
    _frametype = type;
}

int BottomView::scrollpos() {
    return _scrollpos;
}

void BottomView::setScrollPos(int value) {
    _scrollpos = value;
    _scene->update();
}

int BottomView::calculatePageScroll() {
    int gridsize = PAGE_SIZE[_zoomlevel] * (GridWidget::ICON_SIZE[_zoomlevel].x() + GridWidget::SPACING[_zoomlevel]);
     int index = int(floor(float(_scrollpos + gridsize / 2.0) / gridsize));
     if (_frametype == FrameType::PAGESCROLL) {
         return (index % 3) * Preview::BOTTOM_SCREEN_WIDTH;
     }

     if (_frametype == FrameType::BOUNCESCROLL) {
         int bounceIndex = index % 4;
         bounceIndex = bounceIndex < -2 ? -1 : bounceIndex;
         return bounceIndex * Preview::BOTTOM_SCREEN_WIDTH;
     }

     return _scrollpos;
}

void BottomView::onScrollPositionChange(int pos) {
    if (_drawtype == DrawType::TEXTURE) {
        _scrollpos = _frametype == FrameType::SLOWSCROLL ? pos * Preview::SLOWSCROLL_DAMPING : pos;
        _scene->update();
    }
}

void BottomView::onPageScroll(QPointF start, QPointF end) {
    int startPos = _frametype == FrameType::SLOWSCROLL ? int(start.x()) * Preview::SLOWSCROLL_DAMPING : int(start.x());
    int endPos = _frametype == FrameType::SLOWSCROLL ? int(end.x()) * Preview::SLOWSCROLL_DAMPING : int(end.x());

    _animation->setStartValue(startPos);
    _animation->setEndValue(endPos);

    _animation->start();
}

void BottomView::onZoomLevelChanged(int zoom, QMargins) {
    _zoomlevel = zoom;
}

void BottomView::setTexture(QPixmap image) {
    _texture = image.copy(0, 0, 1008, 256);
}

void BottomView::drawBackground(QPainter *p, const QRectF &rect) {
    if (_drawtype == DrawType::TEXTURE) {
        int posX = _scrollpos % 1008;
        if (_frametype == FrameType::PAGESCROLL || _frametype == FrameType::BOUNCESCROLL)
            posX = calculatePageScroll();
        p->drawTiledPixmap(posX, 0, 1008 * 2, 240, _texture);
    } else {
        QGraphicsView::drawBackground(p, rect);
    }
}

BottomView::~BottomView() {
    delete _scene;
    delete _animation;
}

#include "bottomview.moc"
