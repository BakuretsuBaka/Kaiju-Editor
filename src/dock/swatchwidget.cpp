#include <QHBoxLayout>
#include <QColorDialog>

#include "swatchwidget.h"

SwatchWidget::SwatchWidget(QWidget *parent) : QWidget(parent) {

    QHBoxLayout *layout = new QHBoxLayout();

    _swatch = new ColorSwatch(this);
    _title = new QLabel("");
    _indicator = new QLabel("");
    QFontMetrics metrics = QFontMetrics(QFont());
    _title->setMinimumHeight(metrics.height());

    layout->addWidget(_swatch, Qt::AlignVCenter);
    layout->addWidget(_indicator, 0, Qt::AlignVCenter);
    layout->addWidget(_title, Qt::AlignVCenter);

    setLayout(layout);
}

SwatchWidget::~SwatchWidget() {
    delete _title;
    delete _indicator;
    delete _swatch;
}

void SwatchWidget::setTitle(QString value) {
    _title->setText(value);
}

void SwatchWidget::setIndicator(QPixmap pixmap, QString tooltip) {
    _indicator->setPixmap(pixmap);
    _indicator->setToolTip(tooltip);
}

QColor SwatchWidget::color() {
    return _swatch->color();
}

void SwatchWidget::setShowAlpha(bool value) {
    _swatch->setShowAlpha(value);
}

void SwatchWidget::setAccordionWidget(AccordionWidget *obj) {
    _swatch->setAccordionWidget(obj);
}

ColorSwatch *SwatchWidget::swatch() {
    return _swatch;
}
