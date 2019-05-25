#include <QPainter>
#include <QGraphicsDropShadowEffect>
#include <QPropertyAnimation>

#include "cursorwidget.h"
#include "gridwidget.h"

float CursorWidget::MAX_SCALE = 1.05;
int CursorWidget::DURATION = 800;

CursorWidget::CursorWidget(QWidget *parent) : QAbstractButton(parent) {
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#48F7C0"));
    shadow->setBlurRadius(6);
    shadow->setOffset(QPointF(0, 0));
    setGraphicsEffect(shadow);

    _scale = 1.0;

    QPropertyAnimation *scale = new QPropertyAnimation(this, "size");
    scale->setEasingCurve(QEasingCurve::InQuad);
    scale->setDuration(DURATION);
    scale->setLoopCount(-1);
    scale->setStartValue(QSize(80, 80));
    scale->setKeyValueAt(0.5, QSize(80 * MAX_SCALE, 80 * MAX_SCALE));
    scale->setEndValue(QSize(80, 80));

    QPropertyAnimation *color = new QPropertyAnimation(this, "color");
    color->setDuration(DURATION);
    color->setLoopCount(-1);

    color->setStartValue(QColor("#4AF8C2"));
    color->setKeyValueAt(0.5, QColor("#32E79D"));
    color->setEndValue(QColor("#4AF8C2"));

    QPropertyAnimation *position = new QPropertyAnimation(this, "pos");
    position->setEasingCurve(QEasingCurve::InQuad);
    position->setDuration(DURATION);
    position->setLoopCount(-1);

    float offset = (80 * MAX_SCALE - 80) / 2;

    position->setStartValue(QPointF(_origin.x() - 4.0, _origin.y() - 4.0));
    position->setKeyValueAt(0.5, QPointF(_origin.x() - 4.0 - offset, _origin.y() - 4.0 - offset));
    position->setEndValue(QPointF(_origin.x() - 4.0, _origin.y() - 4.0));

    QPropertyAnimation *outlinecolor = new QPropertyAnimation(this, "outline");
    outlinecolor->setDuration(DURATION);
    outlinecolor->setLoopCount(-1);

    outlinecolor->setStartValue(QColor("#4AF8C2"));
    outlinecolor->setKeyValueAt(0.5, QColor("#2DBC7C"));
    outlinecolor->setEndValue(QColor("#4AF8C2"));

    _animation = new QParallelAnimationGroup;
    _animation->addAnimation(scale);
    _animation->addAnimation(color);
    _animation->addAnimation(position);
    _animation->addAnimation(outlinecolor);

    _animation->start();

    _zoom = 0;
}

CursorWidget::~CursorWidget() {
    delete _animation;
}

void CursorWidget::setScale(float value) {
    _scale = value;
}

float CursorWidget::scale() {
    return _scale;
}

void CursorWidget::setColor(QColor value) {
    _color = value;
}

QColor CursorWidget::color() {
    return _color;
}

void CursorWidget::setOutline(QColor value) {
    _outline = value;
}

QColor CursorWidget::outline() {
    return _outline;
}

void CursorWidget::setOrigin(QPointF origin) {
    _origin = origin;

    setGeometry(origin.x(), origin.y(), width(), height());
    updateAnimationPosition();
}

QPointF CursorWidget::origin() {
    return _origin;
}

void CursorWidget::updateAnimationPosition() {
    float zoomsize = 80 * float(GridWidget::ICON_SIZE[_zoom].x()) / GridWidget::ICON_SIZE[0].x();
    float zoomscale = float(GridWidget::ICON_SIZE[_zoom].x()) / GridWidget::ICON_SIZE[0].x();
    float offset = (zoomsize * MAX_SCALE - zoomsize) / 2;

    QPropertyAnimation *position = static_cast<QPropertyAnimation*>(_animation->animationAt(2));
    position->setStartValue(QPointF(_origin.x() - 4.0 * zoomscale, _origin.y() - 4.0 * zoomscale));
    position->setKeyValueAt(0.5, QPointF(_origin.x() - 4.0 * zoomscale - offset, _origin.y() - 4.0 * zoomscale - offset));
    position->setEndValue(QPointF(_origin.x() - 4.0 * zoomscale, _origin.y() - 4.0 * zoomscale));
}

void CursorWidget::setZoom(int zoom) {
    _zoom = zoom;

    updateAnimationPosition();

    float zoomscale = float(GridWidget::ICON_SIZE[_zoom].x()) / GridWidget::ICON_SIZE[0].x();

    QPropertyAnimation *scale = static_cast<QPropertyAnimation*>(_animation->animationAt(0));
    scale->setStartValue(QSize(zoomscale * 80, zoomscale * 80));
    scale->setKeyValueAt(0.5, QSize(zoomscale * 80 * MAX_SCALE, zoomscale * 80 * MAX_SCALE));
    scale->setEndValue(QSize(zoomscale * 80, zoomscale * 80));
}

void CursorWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    _scale = size().width() / 80.0;

    QPainterPath path;

    path.addRoundedRect(0, 0, 80 * _scale, 80 * _scale, 10 * _scale, 10 * _scale);
    path.addRoundedRect(8 * _scale, 8 * _scale, 64 * _scale, 64 * _scale, 4 * _scale, 4 * _scale);

    QPainterPath diamond;
    diamond.moveTo(39 * _scale, -18 * _scale);
    diamond.lineTo(97 * _scale, 40 * _scale);
    diamond.lineTo(40 * _scale, 97 * _scale);
    diamond.lineTo(-18 * _scale, 40 * _scale);
    diamond.lineTo(39 * _scale, -18 * _scale);

    path = path.subtracted(diamond);

    //float zoomscale = float(GridWidget::ICON_SIZE[_zoom].x()) / GridWidget::ICON_SIZE[0].x();

    //p.scale(zoomscale, zoomscale);
    p.setBrush(QColor(Qt::transparent));
    p.setPen(_outline);
    p.fillPath(path, QBrush(QColor("#4AF8C2")));

    QColor color1 = _color;
    color1.setAlpha(0);

    QRadialGradient corner = QRadialGradient(QPointF(16 * _scale, 16 * _scale), 16 * _scale, QPointF(16 * _scale, 16 * _scale));
    corner.setColorAt(0, _color);
    corner.setColorAt(0.7, _color);
    corner.setColorAt(0.9, color1);
    corner.setColorAt(1, color1);

    p.fillPath(path, QBrush(corner));

    corner.setCenter(66 * _scale, 16 * _scale);
    corner.setFocalPoint(66 * _scale, 16 * _scale);

    p.fillPath(path, QBrush(corner));

    corner.setCenter(16 * _scale, 66 * _scale);
    corner.setFocalPoint(16 * _scale, 66 * _scale);

    p.fillPath(path, QBrush(corner));

    corner.setCenter(66 * _scale, 66 * _scale);
    corner.setFocalPoint(66 * _scale, 66 * _scale);

    p.fillPath(path, QBrush(corner));

    p.drawPath(path);
}
