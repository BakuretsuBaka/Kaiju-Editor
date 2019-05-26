#include <QPainter>

#include "openclosebutton.h"
#include "preview.h"

OpenCloseButton::OpenCloseButton(QWidget *parent) : QAbstractButton(parent) {
    _mode = OpenCloseButton::Mode::SINGLE;
    _isclose = false;
}

OpenCloseButton::~OpenCloseButton() {

}

OpenCloseButton::Mode OpenCloseButton::mode() {
    return _mode;
}

void OpenCloseButton::setMode(OpenCloseButton::Mode mode) {
    _mode = mode;
}

QString OpenCloseButton::text() {
    return _text;
}

void OpenCloseButton::setText(QString value) {
    _text = value;

    update();
}

bool OpenCloseButton::isClose() {
    return _isclose;
}

void OpenCloseButton::setIsClose(bool value) {
    _isclose = value;
}

void OpenCloseButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    QPainterPath path;

    int buttonWidth = Preview::BOTTOM_SCREEN_WIDTH;

    path.addRoundedRect(0, 1, buttonWidth, 35, 10, 10);

    if (_mode == OpenCloseButton::Mode::LEFT) {
        QPainterPath clip;
        clip.addRect(106, 1, Preview::BOTTOM_SCREEN_WIDTH, 35);
        path = path.subtracted(clip);
        buttonWidth = 106;
    } else if (_mode == OpenCloseButton::Mode::RIGHT) {
        QPainterPath clip;
        clip.addRect(0, 1, 106, 35);
        path.translate(-106, 0);
        buttonWidth -= 106;
    }

    QLinearGradient gradient;

    if (isDown()) {
        gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 25));
        // Swap dark color and glow. Supposedly.
        gradient.setColorAt(0, QColor("#948F8A"));
        gradient.setColorAt(1, QColor("#C8C4C0"));
        p.setBrush(gradient);
        p.setPen(QColor("#FCFBF7"));
        p.drawPath(path); 
    } else {
        p.setBrush(QColor("#FCFBF7"));
        p.setPen(QColor("#C0BCB8"));
        p.drawPath(path);

        int shadingWidth = buttonWidth;
        if (_mode == OpenCloseButton::Mode::LEFT) {
            p.setClipRect(QRect(0, 0, 105, 25));
            shadingWidth = Preview::BOTTOM_SCREEN_WIDTH;
        } 
        QPointF radius = QPointF(10.0, 10.0);
        if (_mode == OpenCloseButton::Mode::RIGHT) {
            radius.setX(0.0);
        }
        Preview::drawRoundedRectShadow(p, QColor("#E8E5E1"), QRect(0, 2, shadingWidth, 35), radius, 3.0);
        Preview::drawRoundedRectShadow(p, QColor("#E0DCD8"), QRect(0, 5, shadingWidth, 35), radius, 13.0);

        gradient = QLinearGradient(QPointF(0, 13), QPointF(0, 25));
        gradient.setColorAt(0, QColor("#00C8C4C0"));
        gradient.setColorAt(1, QColor("#FFC8C4C0"));

        p.fillRect(0, 13, buttonWidth, 13, QBrush(gradient));
    }

    QFont font = QFont("Nimbus Sans", 13);
    font.setLetterSpacing(QFont::AbsoluteSpacing, 1);

    p.setFont(font);

    int shift = _isclose ? 11 : 0;

    if (isDown()) {
        p.setPen(QColor("#FCFBF7"));
    } else {
        p.setPen(QColor("#FCFBF7"));
        p.drawText(QRect(shift, 4, buttonWidth - shift, 25), Qt::AlignCenter, _text);

        p.setPen(QColor("#4F4C48"));
    }
    p.drawText(QRect(shift, 3, buttonWidth - shift, 25), Qt::AlignCenter, _text);

    if (_isclose) {
        path = QPainterPath();

        path.addRoundedRect(12, 7, 15, 15, 3, 3);

        QPainterPath slash;
        slash.moveTo(15, 11);
        slash.lineTo(23, 18);
        slash.lineTo(24, 17);
        slash.lineTo(16, 10);

        QPainterPath backslash;
        backslash.moveTo(23, 10);
        backslash.lineTo(15, 17);
        backslash.lineTo(16, 18);
        backslash.lineTo(24, 11);

        QPainterPath cross = slash.united(backslash);

        path = path.subtracted(cross);

        p.setPen(QColor(Qt::transparent));
        if (isDown()) {
            p.setBrush(QColor("#FCFBF7"));
        } else {
            p.setBrush(QColor("#FCFBF7"));
            p.drawPath(path);

            path.translate(0, -1);

            p.setBrush(QColor("#4F4C48"));
        }
        p.drawPath(path);
    }
}
