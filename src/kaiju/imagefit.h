// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef IMAGEFIT_H
#define IMAGEFIT_H

#include <QSize>
#include <QString>
class QWidget;

// Lets pictures of any size be used as textures.
namespace ImageFit {
    // The part of a texture of this size that the HOME Menu actually shows.
    QSize visibleSize(const QSize &texture, const QSize &hint = QSize());
    // Returns path when the image already has the right size, otherwise asks how to fit it and
    // returns the path of the fitted copy. Empty if cancelled or unreadable.
    QString ensureSize(const QString &path, const QSize &texture, const QSize &visible, QWidget *parent);
}

#endif // IMAGEFIT_H
