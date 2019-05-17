#include <QGraphicsPixmapItem>
#include <QGraphicsDropShadowEffect>

#include "bottomview.h"
#include "preview.h"

class Texture : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    Texture(const QPixmap &pix) : QObject(), QGraphicsPixmapItem(pix) {
        setCacheMode(DeviceCoordinateCache);
    }
};

class InnerBG : public QObject, public QGraphicsItem {
    Q_OBJECT
    Q_PROPERTY(QPointF pos READ pos WRITE setPos)
public:
    InnerBG() : QObject(), QGraphicsItem() {
        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
        shadow->setColor(QColor("#33000000"));
        shadow->setBlurRadius(6);
        shadow->setOffset(QPointF(0, 1));
        setGraphicsEffect(shadow);
    }
    QRectF boundingRect() const {
        return QRectF(11, 38, 1024 - 11, 172);
    }
    void paint(QPainter *p, const QStyleOptionGraphicsItem *option, QWidget *widget) {
        p->setRenderHints(QPainter::Antialiasing);

        QRectF rect = boundingRect();

        QPainterPath path;
        path.addRoundedRect(rect, 8, 8);

        p->setPen(QColor("#ECEAE6"));
        p->setBrush(QColor("#DFDBD7"));
        p->drawPath(path);
    }
};

BottomView::BottomView(QWidget *parent) : QGraphicsView(parent) {
    _scene = new QGraphicsScene(parent);
    _scene->setSceneRect(0, 0, Preview::BOTTOM_SCREEN_WIDTH, Preview::BOTTOM_SCREEN_HEIGHT);

    setScene(_scene);

    setStyleSheet("border: 0");

    // set plain color
    setBackgroundBrush(QBrush(QColor("#DFDFE7"), Qt::SolidPattern));

    InnerBG *innerBG = new InnerBG();
    _scene->addItem(innerBG);

    QPixmap iconimage(":/resources/preview/bottom-icons.png");
    Texture *icontexture = new Texture(iconimage);

    _scene->addItem(icontexture);
    icontexture->setPos(62, 0);

    // load texture
    /*
    QPixmap image("testing/banner.png");
    Texture *item = new Texture(image);

    _scene->addItem(item);
    */

    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setEnabled(false);
}

BottomView::~BottomView() {
    delete _scene;
}

#include "bottomview.moc"
