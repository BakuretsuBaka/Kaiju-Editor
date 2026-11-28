// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include "imagefit.h"

namespace ImageFit {
    QSize visibleSize(const QSize &texture, const QSize &hint) {
        return hint.isValid() ? hint : texture;
    }

    static QImage compose(const QImage &source, const QSize &texture, const QSize &visible, bool crop) {
        QImage scaled = source.scaled(visible, crop ? Qt::KeepAspectRatioByExpanding : Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        scaled = scaled.copy((scaled.width() - visible.width()) / 2, (scaled.height() - visible.height()) / 2, visible.width(), visible.height());
        QImage result(texture, QImage::Format_ARGB32);
        result.fill(Qt::transparent);
        QPainter p(&result);
        p.drawImage(0, 0, scaled);
        // Repeat the edge pixels into the padding so filtering does not bleed a dark seam.
        int right = texture.width() - visible.width();
        int bottom = texture.height() - visible.height();
        if (right > 0) {
            p.drawImage(QRect(visible.width(), 0, right, visible.height()), scaled, QRect(visible.width() - 1, 0, 1, visible.height()));
        }
        if (bottom > 0) {
            p.drawImage(QRect(0, visible.height(), visible.width(), bottom), scaled, QRect(0, visible.height() - 1, visible.width(), 1));
        }
        p.end();
        return result;
    }

    QString ensureSize(const QString &path, const QSize &texture, const QSize &visible, QWidget *parent) {
        QImage source(path);
        if (source.isNull()) {
            QMessageBox::warning(parent, QObject::tr("Unreadable Image"), QObject::tr("That file could not be read as an image."));
            return QString();
        }
        if (source.size() == texture) {
            return path;
        }
        QMessageBox box(QMessageBox::Question, QObject::tr("Fit Image"),
            QObject::tr("This image is %1 x %2, but this texture needs %3 x %4. How should it be fitted?")
                .arg(source.width()).arg(source.height()).arg(texture.width()).arg(texture.height()), QMessageBox::NoButton, parent);
        QPushButton *crop = box.addButton(QObject::tr("Crop to Fill"), QMessageBox::AcceptRole);
        QPushButton *stretch = box.addButton(QObject::tr("Stretch"), QMessageBox::AcceptRole);
        box.addButton(QMessageBox::Cancel);
        box.exec();
        if (box.clickedButton() != crop && box.clickedButton() != stretch) {
            return QString();
        }
        QImage result = compose(source, texture, visible, box.clickedButton() == crop);

        QFileInfo info(path);
        QString name = QString("%1_fit%2x%3.png").arg(info.completeBaseName()).arg(texture.width()).arg(texture.height());
        QString target = info.dir().filePath(name);
        if (QFile::exists(target) || !result.save(target, "PNG")) {
            // Never overwrite: use a numbered copy in the app's data folder instead.
            QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/fitted");
            dir.mkpath(".");
            target = dir.filePath(QString::number(QDateTime::currentMSecsSinceEpoch()) + "_" + name);
            if (!result.save(target, "PNG")) {
                QMessageBox::warning(parent, QObject::tr("File Write Error"), QObject::tr("The fitted image could not be saved."));
                return QString();
            }
        }
        return target;
    }
}
