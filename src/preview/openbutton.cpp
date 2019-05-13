#include <QPainter>

#include "openbutton.h"
#include "preview.h"

OpenButton::OpenButton(QWidget *parent) : QAbstractButton(parent) {
    _mode = OpenButton::Mode::SINGLE;
    _isclose = false;
}

OpenButton::~OpenButton() {

}

OpenButton::Mode OpenButton::mode() {
    return _mode;
}

void OpenButton::setMode(OpenButton::Mode mode) {
    _mode = mode;
}

QString OpenButton::text() {
    return _text;
}

void OpenButton::setText(QString value) {
    _text = value;

    update();
}

bool OpenButton::isClose() {
    return _isclose;
}

void OpenButton::setIsClose(bool value) {
    _isclose = value;
}

void OpenButton::paintEvent(QPaintEvent *) {
    QPainter p(this);

    p.setRenderHints(QPainter::Antialiasing | QPainter::TextAntialiasing);

    // SINGLE mode
    QPainterPath path;

    int buttonWidth = Preview::BOTTOM_SCREEN_WIDTH + 2;

    path.addRoundedRect(0, 1, buttonWidth, 36, 10, 10);

    if (_mode == OpenButton::Mode::LEFT) {
        QPainterPath clip;
        clip.addRect(106, 1, Preview::BOTTOM_SCREEN_WIDTH, 36);
        path = path.subtracted(clip);
        buttonWidth = 106;
    } else if (_mode == OpenButton::Mode::RIGHT) {
        QPainterPath clip;
        clip.addRect(0, 1, 106, 36);
        path.translate(-106, 0);
        buttonWidth -= 106;
    }

    QLinearGradient gradient;

    if (isDown()) {
        gradient = QLinearGradient(QPointF(0, 0), QPointF(0, 26));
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
        if (_mode == OpenButton::Mode::LEFT) {
            p.setClipRect(QRect(0, 0, 105, 26));
            shadingWidth = Preview::BOTTOM_SCREEN_WIDTH;
        } 
        Preview::drawRoundedRectShadow(p, QColor("#E8E5E1"), QRect(0, 2, shadingWidth, 36), 10.0, 3.0);
        Preview::drawRoundedRectShadow(p, QColor("#E0DCD8"), QRect(0, 5, shadingWidth, 36), 10.0, 13.0);

        gradient = QLinearGradient(QPointF(0, 13), QPointF(0, 26));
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
        p.drawText(QRect(shift, 4, buttonWidth - shift, 26), Qt::AlignCenter, _text);

        p.setPen(QColor("#4F4C48"));
    }
    p.drawText(QRect(shift, 3, buttonWidth - shift, 26), Qt::AlignCenter, _text);

    if (_isclose) {
        path = QPainterPath();

        path.addRoundedRect(12, 6, 15, 15, 3, 3);

        QPainterPath slash;
        slash.moveTo(15, 10);
        slash.lineTo(23, 17);
        slash.lineTo(24, 16);
        slash.lineTo(16, 9);

        QPainterPath backslash;
        backslash.moveTo(23, 9);
        backslash.lineTo(15, 16);
        backslash.lineTo(16, 17);
        backslash.lineTo(24, 10);

        QPainterPath cross = slash.united(backslash);

        path = path.subtracted(cross);

        p.setPen(QColor(Qt::transparent));
        if (isDown()) {
            p.setBrush(QColor("#FCFBF7"));
        } else {
            p.setBrush(QColor("#4F4C48"));
        }
        p.drawPath(path);
    }
}
