#include <QPainter>
#include <QFontMetrics>
#include <QColorDialog>

#include "colorswatch.h"

ColorSwatch::ColorSwatch(QWidget *parent) : QAbstractButton(parent) {
    _showAlpha = false;
    _color = QColor(Qt::transparent);
    QFontMetrics metrics = QFontMetrics(QFont());
    setMinimumSize(QSize(metrics.height(), metrics.height()));
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    connect(this, &QAbstractButton::clicked, this, &ColorSwatch::selectColor);
}

ColorSwatch::~ColorSwatch() {
}

void ColorSwatch::setColor(QColor value) {
    _color = value;
}

QColor ColorSwatch::color() {
    return _color;
}

void ColorSwatch::setShowAlpha(bool value) {
    _showAlpha = value;
}

void ColorSwatch::setAccordionWidget(AccordionWidget *value) {
    _accordionwidget = value;
    connect(this, &ColorSwatch::stateChanged, _accordionwidget, &AccordionWidget::onAvailabilityChanged);
}

void ColorSwatch::selectColor() {
    emit stateChanged(false);
    const QColorDialog::ColorDialogOptions options = QFlag(_showAlpha ? QColorDialog::ShowAlphaChannel : 0 |QColorDialog::DontUseNativeDialog);
    const QColor color = QColorDialog::getColor(_color, this, tr("Color Picker"), options);

    if (color.isValid()) {
        _color = color;
    }
    emit stateChanged(true);
}

void ColorSwatch::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing);

    p.fillRect(0, 0, width(), height(), QColor("#303030"));

    p.fillRect(0, 0, width() / 2, height() / 2, QColor("#404040"));
    p.fillRect(width() / 2, height() / 2, width() / 2, height() / 2, QColor("#404040"));

    p.setPen(QColor("#DAF8E0"));
    p.setBrush(_color);
    p.drawRect(0, 0, width(), height());
}
