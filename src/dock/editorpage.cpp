// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include "editorpage.h"

#include <QScrollBar>

EditorPage::EditorPage(QWidget *contents, QWidget *parent) : QScrollArea(parent) {
    setWidget(contents);
    setWidgetResizable(true);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    setFrameShape(QFrame::NoFrame);
}

void EditorPage::setEnabled(bool value) {
    if (widget() != nullptr) {
        widget()->setEnabled(value);
    }
}

void EditorPage::setFitsContents(bool value) {
    _fitscontents = value;
    setHorizontalScrollBarPolicy(value ? Qt::ScrollBarAlwaysOff : Qt::ScrollBarAsNeeded);
    updateGeometry();
}

QSize EditorPage::minimumSizeHint() const {
    QSize size = QScrollArea::minimumSizeHint();
    if (_fitscontents && widget() != nullptr) {
        size.setWidth(widget()->minimumSizeHint().width() + verticalScrollBar()->sizeHint().width());
    }
    return size;
}
