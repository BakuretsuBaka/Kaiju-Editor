// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef PATHLABEL_H
#define PATHLABEL_H

#include <QLabel>
#include <QPainter>
#include <QStyle>

// A label for file paths: a long one is shortened in the middle, so the file name stays
// readable, and the full path is shown as a tooltip.
class PathLabel : public QLabel {
    public:
        using QLabel::QLabel;

        // A long path must never widen the panel it sits in.
        QSize minimumSizeHint() const override {
            return QSize(40, QLabel::minimumSizeHint().height());
        }

    protected:
        void paintEvent(QPaintEvent *) override {
            QString shown = fontMetrics().elidedText(text(), Qt::ElideMiddle, contentsRect().width());
            if (shown != text()) {
                setToolTip(text());
            }
            QPainter painter(this);
            style()->drawItemText(&painter, contentsRect(), Qt::AlignLeft | Qt::AlignVCenter, palette(), isEnabled(), shown, foregroundRole());
        }
};

#endif // PATHLABEL_H
