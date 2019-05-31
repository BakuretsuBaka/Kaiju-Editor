#include <QPainter>

#include "consolebutton.h"

ConsoleButton::ConsoleButton(QWidget * parent) : QAbstractButton(parent) {
    _normal.load(":/resources/skins/3ds/buttonbase.png");
    _pressed.load(":/resources/skins/3ds/buttonbase-down.png");
    resize(_normal.size());
    setFixedSize(_normal.size());
    setCheckable(true);
    setChecked(true);
}

void ConsoleButton::setIcon(QString path) {
    _icon.load(path);

    QImage off(_icon.width(), _icon.height(), QImage::Format_ARGB32_Premultiplied);
    off.fill(QColor("#BDBDBD"));

    QImage on(_icon.width(), _icon.height(), QImage::Format_ARGB32_Premultiplied);
    on.fill(QColor(Qt::white));

    _iconoff = _icon.toImage();
    _iconon = _icon.toImage();

    QPainter p;

    p.begin(&_iconoff);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.drawImage(0, 0, off);
    p.end();

    p.begin(&_iconon);
    p.setCompositionMode(QPainter::CompositionMode_SourceIn);
    p.drawImage(0, 0, on);
    p.end();
}

void ConsoleButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    QImage icon = isChecked() ? _iconon : _iconoff;

    float posy = 0;

    if (isDown()) {
        p.drawPixmap(0, 0, width(), height(), _pressed);
        posy++;
    } else {
        p.drawPixmap(0, 0, width(), height(), _normal);
    }

    p.drawImage(0, posy, icon);
}
