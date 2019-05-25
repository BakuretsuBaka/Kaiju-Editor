#include <math.h>

#include "bottomwidget.h"
#include "preview.h"

BottomWidget::BottomWidget(QWidget *parent) : QFrame(parent) {
    _fakebutton = new FakeButton(this);
    _zoomwidget = new ZoomWidget(this);

    _zoomwidget->setGeometry(Preview::BOTTOM_SCREEN_WIDTH - 51, 0, 59, 38);

    _openclosewidget = new OpenCloseWidget(this);

    _openclosewidget->setGeometry(0, 214, Preview::BOTTOM_SCREEN_WIDTH, 26);

    _gridwidget = new GridWidget(this);

    _gametext = new GameTextWidget(this);

    _gametext->setGeometry(-4, 46, Preview::BOTTOM_SCREEN_WIDTH, 90);

    _gridcursor = new CursorOverlay(this);

    _gridcursor->setGeometry(0, 32, Preview::BOTTOM_SCREEN_WIDTH, GridWidget::BG_HEIGHT + 12);

    _leftarrow = new ArrowButton(this);
    _leftarrow->setGeometry(0, (Preview::BOTTOM_SCREEN_HEIGHT - 70.0) / 2, _leftarrow->boundingRect().width(), _leftarrow->boundingRect().height());
    _leftarrow->hide();

    _rightarrow = new ArrowButton(this);
    _rightarrow->setDirection(ArrowButton::Direction::RIGHT);
    _rightarrow->setGeometry(Preview::BOTTOM_SCREEN_WIDTH - _rightarrow->boundingRect().width() / 4, (Preview::BOTTOM_SCREEN_HEIGHT - 70.0) / 2, _rightarrow->boundingRect().width(), _rightarrow->boundingRect().height());

    _zoomwidget->updateZoomLevel(_gridwidget->zoomLevel());

    connect(_leftarrow, &QAbstractButton::clicked, _gridwidget, &GridWidget::scrollLeft);
    connect(_leftarrow, &ArrowButton::pressedTimer, _gridwidget, &GridWidget::scrollLeft);
    connect(_rightarrow, &QAbstractButton::clicked, _gridwidget, &GridWidget::scrollRight);
    connect(_rightarrow, &ArrowButton::pressedTimer, _gridwidget, &GridWidget::scrollRight);
    connect(_gridwidget, &GridWidget::updateArrows, _leftarrow, &ArrowButton::updateVisibility);
    connect(_gridwidget, &GridWidget::updateArrows, _rightarrow, &ArrowButton::updateVisibility);

    connect(_zoomwidget, &ZoomWidget::zoomInClicked, _gridwidget, &GridWidget::zoomIn);
    connect(_zoomwidget, &ZoomWidget::zoomOutClicked, _gridwidget, &GridWidget::zoomOut);
    connect(_gridwidget, &GridWidget::zoomLevelChanged, _zoomwidget, &ZoomWidget::updateZoomLevel);
    connect(_gridwidget, &GridWidget::zoomLevelChanged, _gridcursor, &CursorOverlay::changeZoom);
    connect(_gridwidget, &GridWidget::zoomLevelChanged, _gametext, &GameTextWidget::onZoomLevelChanged);
    connect(_gridwidget, &GridWidget::iconClicked, _gridcursor, &CursorOverlay::updatePosition);
    connect(_gridwidget, &GridWidget::iconChanged, _openclosewidget, &OpenCloseWidget::onCursorChange);
    connect(_gridwidget, &GridWidget::iconChanged, _gametext, &GameTextWidget::onIconChanged);
}

BottomWidget::~BottomWidget() {
    delete _fakebutton;
    delete _zoomwidget;
    delete _openclosewidget;
    delete _leftarrow;
    delete _rightarrow;
    delete _gridwidget;
    delete _gridcursor;
    delete _gametext;
}

GridWidget * BottomWidget::gridwidget() {
    return _gridwidget;
}

void BottomWidget::mousePressEvent(QMouseEvent *event) {
    event->accept();
}

void BottomWidget::mouseMoveEvent(QMouseEvent *event) {
    event->accept();
}
