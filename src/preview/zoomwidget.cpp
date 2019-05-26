#include <QPainter>
#include <QGraphicsDropShadowEffect>

#include "zoomwidget.h"

ZoomWidget::ZoomWidget(QWidget *parent) : QWidget(parent) {
    _minzoomlevel = 0;
    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setColor(QColor("#33000000"));
    shadow->setBlurRadius(6);
    shadow->setOffset(QPointF(0, 1));
    setGraphicsEffect(shadow);

    _zoominbutton = new ZoomInButton(this);
    _zoominbutton->setGeometry(26, 0, 26, 32);

    _zoomoutbutton = new ZoomOutButton(this);
    _zoomoutbutton->setGeometry(0, 0, 24, 32);

    connect(_zoominbutton, &QAbstractButton::clicked, this, &ZoomWidget::slot_zoomInClicked);
    connect(_zoomoutbutton, &QAbstractButton::clicked, this, &ZoomWidget::slot_zoomOutClicked);
}

ZoomWidget::~ZoomWidget() {
    delete _zoominbutton;
    delete _zoomoutbutton;
}

void ZoomWidget::setMinZoomLevel(int value) {
    _minzoomlevel = value;
}

void ZoomWidget::slot_zoomInClicked() {
    emit zoomInClicked();
}

void ZoomWidget::slot_zoomOutClicked() {
    emit zoomOutClicked();
}

void ZoomWidget::updateZoomLevel(int zoom) {
    _zoominbutton->setEnabled(true);
    _zoomoutbutton->setEnabled(true);
    if (zoom == _minzoomlevel) {
        _zoomoutbutton->setEnabled(false);
    } else if (zoom == 5) {
        _zoominbutton->setEnabled(false);
    }
}

void ZoomWidget::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    QPainterPath path;

    path.addRoundedRect(0, -8, 59, 38, 8, 8);

    QLinearGradient gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 38));
    gradient.setColorAt(0, QColor("#F0F0F0"));
    gradient.setColorAt(1, QColor("#E9E9EA"));
    p.setClipRect(QRect(0, 0, 59, 38));
    p.setBrush(gradient);

    QPen pen = QPen(QColor("#FFFFFF"));
    pen.setWidthF(2.0);
    pen.setCosmetic(false);

    p.setPen(pen);
    p.drawPath(path);

    gradient = QLinearGradient(QPointF(0, 3), QPointF(0, 27));
    gradient.setColorAt(0, QColor("#00C4C4C4"));
    gradient.setColorAt(5.0 / 24, QColor("#FFC4C4C4"));
    gradient.setColorAt(19.0 / 24, QColor("#FFC4C4C4"));
    gradient.setColorAt(1, QColor("#00C4C4C4"));

    p.fillRect(24, 3, 1, 24, QBrush(gradient));

    gradient.setColorAt(0, QColor("#00FFFFFF"));
    gradient.setColorAt(5.0 / 24, QColor("#FFFFFFFF"));
    gradient.setColorAt(19.0 / 24, QColor("#FFFFFFFF"));
    gradient.setColorAt(1, QColor("#00FFFFFF"));

    p.fillRect(25, 3, 1, 24, QBrush(gradient));
}
