#include <QPainter>
#include <QSizeGrip>
#include <QDebug>

#include "consolewidget.h"
#include "preview/preview.h"

ConsoleWidget::ConsoleWidget(QWidget *parent) : QFrame(parent) {
    _pixmap.load(":/resources/skins/3ds/frame.png");
    resize(_pixmap.size());
    setFixedSize(_pixmap.size());

    _widget = new QWidget(this);

    _widget->resize(_pixmap.size());
    _widget->setFixedSize(_pixmap.size());

    _colorsbutton = new ConsoleButton(this);
    _colorsbutton->setGeometry(649, 484, _colorsbutton->width(), _colorsbutton->height());
    _colorsbutton->setIcon(":/resources/skins/icons/colors.png");

    _texturesbutton = new ConsoleButton(this);
    _texturesbutton->setGeometry(609, 523, _texturesbutton->width(), _texturesbutton->height());
    _texturesbutton->setIcon(":/resources/skins/icons/textures.png");

    // TODO - add consolewidget contents
    _topview = new TopView(_widget);
    _topview->setGeometry(161, 84, Preview::TOP_SCREEN_WIDTH, Preview::TOP_SCREEN_HEIGHT);
    _topview->raise();

    _bottomview = new BottomView(_widget);
    _bottomview->setGeometry(204, 425, Preview::BOTTOM_SCREEN_WIDTH, Preview::BOTTOM_SCREEN_HEIGHT);
    _bottomview->raise();

    _bottomview->show();

    _bottomwidget = new BottomWidget(_widget);
    _bottomwidget->setGeometry(204, 425, Preview::BOTTOM_SCREEN_WIDTH, Preview::BOTTOM_SCREEN_HEIGHT);

    connect(_bottomwidget->gridwidget(), &GridWidget::iconChanged, _topview, &TopView::onIconChange);
    connect(_bottomwidget->gridwidget(), &GridWidget::scrollPositionChanged, _topview, &TopView::onScrollPositionChange);
    connect(_bottomwidget->gridwidget(), &GridWidget::pageScroll, _topview, &TopView::onPageScroll);
    connect(_bottomwidget->gridwidget(), &GridWidget::scrollPositionChanged, _bottomview, &BottomView::onScrollPositionChange);
    connect(_bottomwidget->gridwidget(), &GridWidget::pageScroll, _bottomview, &BottomView::onPageScroll);
    connect(_bottomwidget->gridwidget(), &GridWidget::zoomLevelChanged, _bottomview, &BottomView::onZoomLevelChanged);

    _bottomwidget->gridwidget()->setScreenIndex(0);

    QSizeGrip *sizeGrip = new QSizeGrip(_widget);

    sizeGrip->setGeometry(_pixmap.size().width() - 20, _pixmap.size().height() - 20, 20, 20);
}

ConsoleWidget::~ConsoleWidget() {
    delete _topview;
    delete _bottomview;
    delete _widget;
}

TopView *ConsoleWidget::topview() {
    return _topview;
}

BottomView *ConsoleWidget::bottomview() {
    return _bottomview;
}

void ConsoleWidget::onTopDrawTypeChanged(QMap<QString, QVariant> data) {

    int type = data["type"].toInt();

    switch(type) {
        case 0:
        default:
            _topview->setDrawType(static_cast<TopView::DrawType>(type));
            break;
        case 1:
            _topview->setDrawType(static_cast<TopView::DrawType>(type));
            _topview->setColor(qvariant_cast<QColor>(data["color"]));
            _topview->setAlpha(data["alpha"].toFloat());
            _topview->setGradientAlpha(data["gradientalpha"].toFloat());
            _topview->setGradientBrightness(data["gradientbrightness"].toFloat());
            _topview->setAlphaExt(data["alphaext"].toFloat());
            _topview->setTexture(TopView::DEFAULT_TEXTURE);
            _topview->setTextureExt(TopView::DEFAULT_TEXTURE);
            break;
        case 2:
            _topview->setDrawType(static_cast<TopView::DrawType>(type));
            _topview->setColor(qvariant_cast<QColor>(data["color"]));
            _topview->setAlpha(data["alpha"].toFloat());
            _topview->setGradientAlpha(data["gradientalpha"].toFloat());
            _topview->setGradientBrightness(data["gradientbrightness"].toFloat());
            _topview->setAlphaExt(data["alphaext"].toFloat());
            _topview->setTexture(data["texture"].toString());
            _topview->setTextureExt(data["textureext"].toString());
            break;
        case 3:
            if (!data["texture"].toString().isEmpty()) {
                _topview->setFrameType(static_cast<TopView::FrameType>(data["frame"].toInt()));
                _topview->setDrawType(static_cast<TopView::DrawType>(type));
                _topview->setTexture(data["texture"].toString());
            }
            break;
    }
}

void ConsoleWidget::onBottomDrawTypeChanged(QMap<QString, QVariant> data) {

    int type = data["type"].toInt();

    switch(type) {
        case 0:
        default:
            break;
        case 1:
            break;
        case 2:
            if (!data["texture"].toString().isEmpty()) {
                _topview->setFrameType(static_cast<TopView::FrameType>(data["frame"].toInt()));
                _topview->setTexture(data["texture"].toString());
                _topview->setDrawType(static_cast<TopView::DrawType>(type));
            }
            break;
    }
}

ConsoleButton *ConsoleWidget::colorsButton() {
    return _colorsbutton;
}

ConsoleButton *ConsoleWidget::texturesButton() {
    return _texturesbutton;
}

void ConsoleWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);
    p.drawPixmap(0, 0, width(), height(), _pixmap);
}
