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

BottomView::BottomView(QWidget *parent) : QGraphicsView(parent) {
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
