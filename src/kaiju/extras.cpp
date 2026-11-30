// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include "extras.h"
#include "audio.h"
#include "packs.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

namespace Extras {

static const int TOP_WIDTH = 412;
static const int BOTTOM_WIDTH = 320;
static const int SCREEN_HEIGHT = 240;
static const int BGM_LIMIT = 3371008;
static const int SFX_LIMIT = 0x2dc00;

// The 3DS XL and 2DS gaps are measured from their preview skins, which draw both screens at their
// real pixel size: the bottom screen's top minus the top screen's bottom.
QList<Console> consoles() {
    return {{"3DS", 92, "3ds"}, {"3DS XL", 70, "3dsxl"}, {"2DS", 30, "2ds"},
            {"New 3DS", 88, ""}, {"New 3DS XL", 73, "new3dsxl"}, {"New 2DS XL", 85, "new2dsxl"}};
}

// Places a visible area at the top left of a 512x256 texture and repeats its edges into the padding.
static QImage texture(const QImage &visible) {
    QImage result(512, 256, QImage::Format_ARGB32);
    result.fill(Qt::black);
    QPainter p(&result);
    p.drawImage(0, 0, visible);
    p.drawImage(QRect(visible.width(), 0, 512 - visible.width(), visible.height()), visible, QRect(visible.width() - 1, 0, 1, visible.height()));
    p.drawImage(QRect(0, visible.height(), visible.width(), 256 - visible.height()), visible, QRect(0, visible.height() - 1, visible.width(), 1));
    p.drawImage(QRect(visible.width(), visible.height(), 512 - visible.width(), 256 - visible.height()), visible, QRect(visible.width() - 1, visible.height() - 1, 1, 1));
    return result;
}

void splitBothScreens(const QImage &source, bool crop, int gap, QImage *top, QImage *bottom) {
    const QSize size(TOP_WIDTH, SCREEN_HEIGHT * 2 + gap);
    QImage whole = source.scaled(size, crop ? Qt::KeepAspectRatioByExpanding : Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
    whole = whole.copy((whole.width() - size.width()) / 2, (whole.height() - size.height()) / 2, size.width(), size.height());
    *top = texture(whole.copy(0, 0, TOP_WIDTH, SCREEN_HEIGHT));
    *bottom = texture(whole.copy((TOP_WIDTH - BOTTOM_WIDTH) / 2, SCREEN_HEIGHT + gap, BOTTOM_WIDTH, SCREEN_HEIGHT));
}

QImage joinBothScreens(const QImage &top, const QImage &bottom, int gap) {
    QImage result(TOP_WIDTH, SCREEN_HEIGHT * 2 + gap, QImage::Format_ARGB32);
    result.fill(Qt::transparent);
    QPainter p(&result);
    if (!top.isNull()) {
        p.drawImage(QPoint(0, 0), top, QRect(0, 0, TOP_WIDTH, SCREEN_HEIGHT));
    }
    if (!bottom.isNull()) {
        p.drawImage(QPoint((TOP_WIDTH - BOTTOM_WIDTH) / 2, SCREEN_HEIGHT + gap), bottom, QRect(0, 0, BOTTOM_WIDTH, SCREEN_HEIGHT));
    }
    return result;
}

// Asks which console the hinge gap should match; starts at the preview's skin. -1 if cancelled.
static int chooseGap(QWidget *parent) {
    const QString skin = QSettings().value("skin", "new3dsxl").toString();
    QStringList names;
    int current = -1;
    for (const Console &console : consoles()) {
        if (skin == console.skin) {
            current = names.size();
        }
        names << console.name;
    }
    if (current < 0) {
        current = names.indexOf("New 3DS XL");
    }
    bool ok = false;
    QString choice = QInputDialog::getItem(parent, QObject::tr("Both Screens, One Picture"),
        QObject::tr("The hinge hides a strip of the picture. Which console should it match?"), names, current, false, &ok);
    return ok ? consoles()[names.indexOf(choice)].gap : -1;
}

void importBothScreens(KameWidget *window, QString path) {
    if (path.isEmpty()) {
        path = QFileDialog::getOpenFileName(window, QObject::tr("Both Screens, One Picture"), QString(),
            QObject::tr("Images (*.png *.jpg *.jpeg *.gif *.bmp *.webp)"));
    }
    if (path.isEmpty()) {
        return;
    }
    QImage source(path);
    if (source.isNull()) {
        QMessageBox::warning(window, QObject::tr("Unreadable Image"), QObject::tr("That file could not be read as an image."));
        return;
    }
    int gap = chooseGap(window);
    if (gap < 0) {
        return;
    }
    bool crop = true;
    if (source.size() != QSize(TOP_WIDTH, SCREEN_HEIGHT * 2 + gap)) {
        QMessageBox box(QMessageBox::Question, QObject::tr("Fit Image"),
            QObject::tr("This image is %1 x %2, and both screens together are %3 x %4. How should it be fitted?")
                .arg(source.width()).arg(source.height()).arg(TOP_WIDTH).arg(SCREEN_HEIGHT * 2 + gap), QMessageBox::NoButton, window);
        QPushButton *fill = box.addButton(QObject::tr("Crop to Fill"), QMessageBox::AcceptRole);
        QPushButton *stretch = box.addButton(QObject::tr("Stretch"), QMessageBox::AcceptRole);
        box.addButton(QMessageBox::Cancel);
        box.exec();
        if (box.clickedButton() != fill && box.clickedButton() != stretch) {
            return;
        }
        crop = box.clickedButton() == fill;
    }
    QImage top, bottom;
    splitBothScreens(source, crop, gap, &top, &bottom);
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/both-screens");
    dir.mkpath(".");
    QString base = QString::number(QDateTime::currentMSecsSinceEpoch()) + "_" + QFileInfo(path).completeBaseName();
    QString topPath = dir.filePath(base + "_top.png");
    QString bottomPath = dir.filePath(base + "_bottom.png");
    if (!top.save(topPath, "PNG") || !bottom.save(bottomPath, "PNG")) {
        QMessageBox::warning(window, QObject::tr("File Write Error"), QObject::tr("The wallpapers could not be saved."));
        return;
    }
    window->applyEdit([topPath, bottomPath]() {
        SourceFile::topdraw = 3;
        SourceFile::topframe = 0;
        SourceFile::toptexture[0] = topPath;
        SourceFile::bottomdraw = 2;
        SourceFile::bottomframe = 0;
        SourceFile::bottomtexture[0] = bottomPath;
    });
    window->showPage(KameWidget::TEXTURES);
}

void exportBothScreens(KameWidget *window) {
    // Only single frame wallpapers can be joined.
    QImage top = SourceFile::topdraw == 3 && SourceFile::topframe == 0 ? QImage(SourceFile::toptexture[0]) : QImage();
    QImage bottom = SourceFile::bottomdraw == 2 && SourceFile::bottomframe == 0 ? QImage(SourceFile::bottomtexture[0]) : QImage();
    if (top.isNull() && bottom.isNull()) {
        QMessageBox::information(window, QObject::tr("Both Screens, One Picture"),
            QObject::tr("The theme needs a single frame wallpaper on at least one screen."));
        return;
    }
    int gap = chooseGap(window);
    if (gap < 0) {
        return;
    }
    QString path = QFileDialog::getSaveFileName(window, QObject::tr("Export"), "both-screens.png", QObject::tr("PNG image (*.png)"));
    if (!path.isEmpty() && !joinBothScreens(top, bottom, gap).save(path, "PNG")) {
        QMessageBox::warning(window, QObject::tr("File Write Error"), QObject::tr("The file could not be exported."));
    }
}

// ------------------------------------------------------------------ Colors and flags

static QList<QPair<QString, QMap<QString, QColor>*>> plainMaps() {
    return {{"cursor", &SourceFile::cursorcolors}, {"folder", &SourceFile::foldercolors}, {"file", &SourceFile::filecolors},
        {"arrowbase", &SourceFile::arrowbuttonbasecolors}, {"arrow", &SourceFile::arrowbuttonarrowcolors},
        {"bottomcorner", &SourceFile::bottomcornercolors}, {"topcorner", &SourceFile::topcornercolors},
        {"folderview", &SourceFile::folderviewcolors}, {"gametext", &SourceFile::gametextcolors}, {"demotext", &SourceFile::demotextcolors},
        {"bottomouter", &SourceFile::bottomoutercolors}, {"bottominner", &SourceFile::bottominnercolors}};
}

static QList<QPair<QString, QMap<QString, QVariant>*>> mixedMaps() {
    return {{"open", &SourceFile::opencolors}, {"close", &SourceFile::closecolors},
        {"folderback", &SourceFile::folderbackbuttoncolors}, {"top", &SourceFile::topcolors}};
}

static QList<QPair<QString, bool*>> switches() {
    return {{"cursor", &SourceFile::cursorcolorEnabled}, {"folder", &SourceFile::foldercolorEnabled}, {"file", &SourceFile::filecolorEnabled},
        {"openclose", &SourceFile::openclosecolorEnabled}, {"folderback", &SourceFile::folderbackbuttoncolorEnabled},
        {"arrowbase", &SourceFile::arrowbuttonbasecolorEnabled}, {"arrow", &SourceFile::arrowbuttonarrowcolorEnabled},
        {"bottomcorner", &SourceFile::bottomcornercolorEnabled}, {"topcorner", &SourceFile::topcornercolorEnabled},
        {"folderview", &SourceFile::folderviewcolorEnabled}, {"gametext", &SourceFile::gametextcolorEnabled},
        {"demotext", &SourceFile::demotextcolorEnabled}, {"gametextHidden", &SourceFile::gametextcolorHidden}};
}

QJsonObject colorsToJson() {
    QJsonObject groups;
    auto isColor = [](const QVariant &v) { return v.userType() == QMetaType::QColor; };
    for (const auto &entry : plainMaps()) {
        QJsonObject group;
        for (auto it = entry.second->cbegin(); it != entry.second->cend(); ++it) {
            if (it.value().isValid()) {
                group[it.key()] = it.value().name(QColor::HexArgb);
            }
        }
        groups[entry.first] = group;
    }
    for (const auto &entry : mixedMaps()) {
        QJsonObject group;
        for (auto it = entry.second->cbegin(); it != entry.second->cend(); ++it) {
            if (isColor(it.value())) {
                if (it.value().value<QColor>().isValid()) {
                    group[it.key()] = it.value().value<QColor>().name(QColor::HexArgb);
                }
            } else {
                group[it.key()] = it.value().toDouble();
            }
        }
        groups[entry.first] = group;
    }
    return groups;
}

void colorsFromJson(const QJsonObject &groups) {
    for (const auto &entry : plainMaps()) {
        const QJsonObject group = groups.value(entry.first).toObject();
        for (auto it = group.begin(); it != group.end(); ++it) {
            QColor color(it.value().toString());
            if (color.isValid()) {
                (*entry.second)[it.key()] = color;
            }
        }
    }
    for (const auto &entry : mixedMaps()) {
        const QJsonObject group = groups.value(entry.first).toObject();
        for (auto it = group.begin(); it != group.end(); ++it) {
            if (it.value().isDouble()) {
                (*entry.second)[it.key()] = it.value().toDouble();
            } else if (QColor(it.value().toString()).isValid()) {
                (*entry.second)[it.key()] = QColor(it.value().toString());
            }
        }
    }
}

QJsonObject flagsToJson() {
    QJsonObject flags;
    for (const auto &entry : switches()) {
        flags[entry.first] = *entry.second;
    }
    flags["topDraw"] = SourceFile::topdraw;
    flags["topFrame"] = SourceFile::topframe;
    flags["bottomDraw"] = SourceFile::bottomdraw;
    flags["bottomFrame"] = SourceFile::bottomframe;
    return flags;
}

void flagsFromJson(const QJsonObject &flags) {
    for (const auto &entry : switches()) {
        if (flags.contains(entry.first)) {
            *entry.second = flags.value(entry.first).toBool();
        }
    }
    auto number = [&flags](const char *name, int *target, int count) {
        if (flags.contains(name)) {
            *target = qBound(0, flags.value(name).toInt(), count - 1);
        }
    };
    number("topDraw", &SourceFile::topdraw, SourceFile::TOPDRAW.size());
    number("topFrame", &SourceFile::topframe, SourceFile::TOPFRAME.size());
    number("bottomDraw", &SourceFile::bottomdraw, SourceFile::BOTTOMDRAW.size());
    number("bottomFrame", &SourceFile::bottomframe, SourceFile::BOTTOMFRAME.size());
}

void exportSettings(KameWidget *window, bool flags) {
    QString path = QFileDialog::getSaveFileName(window, QObject::tr("Export"), flags ? "theme-flags.json" : "theme-colors.json",
        QObject::tr("JSON files (*.json)"));
    if (path.isEmpty()) {
        return;
    }
    QJsonObject document;
    document[flags ? "kaiju-flags" : "kaiju-theme-colors"] = flags ? flagsToJson() : colorsToJson();
    QFile file(path);
    QByteArray json = QJsonDocument(document).toJson();
    if (!file.open(QIODevice::WriteOnly) || file.write(json) != json.size()) {
        QMessageBox::warning(window, QObject::tr("File Write Error"), QObject::tr("The file could not be exported."));
    }
}

void importSettings(KameWidget *window) {
    QString path = QFileDialog::getOpenFileName(window, QObject::tr("Import Colors or Flags"), QString(), QObject::tr("JSON files (*.json)"));
    if (path.isEmpty()) {
        return;
    }
    QFile file(path);
    QJsonObject document;
    if (file.open(QIODevice::ReadOnly) && file.size() < 1024 * 1024) {
        document = QJsonDocument::fromJson(file.readAll()).object();
    }
    if (!document.contains("kaiju-flags") && !document.contains("kaiju-theme-colors")) {
        QMessageBox::warning(window, QObject::tr("Import Colors or Flags"), QObject::tr("The file could not be read."));
        return;
    }
    window->applyEdit([&document]() {
        flagsFromJson(document.value("kaiju-flags").toObject());
        colorsFromJson(document.value("kaiju-theme-colors").toObject());
    });
}

// ------------------------------------------------------------------ Checks and sound

QStringList themeProblems() {
    QStringList problems;
    QFileInfo music(SourceFile::bgm);
    if (music.isFile()) {
        if (music.size() > BGM_LIMIT) {
            problems << QObject::tr("The music is %1 KB, over the %2 KB a theme may have.").arg(music.size() / 1024).arg(BGM_LIMIT / 1024);
        }
        Audio::Data audio = Audio::load(SourceFile::bgm);
        if (audio.isValid()) {
            if (audio.channels.size() != 2) {
                problems << QObject::tr("The music is not stereo; theme music has to be.");
            }
            if (!audio.loop) {
                problems << QObject::tr("The music does not loop, so it plays once and then stops.");
            }
        }
    }
    qint64 total = 0;
    for (const QString &sound : SourceFile::sfxes) {
        QFileInfo info(sound);
        total += info.isFile() ? info.size() : 0;
    }
    if (total > SFX_LIMIT) {
        problems << QObject::tr("The sound effects take %1 KB, over the %2 KB a theme may have.").arg(total / 1024).arg(SFX_LIMIT / 1024);
    }
    return problems;
}

bool confirmProblems(QWidget *parent) {
    QStringList problems = themeProblems();
    if (problems.isEmpty()) {
        return true;
    }
    QMessageBox box(QMessageBox::Warning, QObject::tr("Theme Check"),
        QObject::tr("This theme will not work properly on a 3DS:") + "\n\n" + problems.join("\n"), QMessageBox::Cancel, parent);
    QPushButton *proceed = box.addButton(QObject::tr("Continue Anyway"), QMessageBox::AcceptRole);
    box.exec();
    return box.clickedButton() == proceed;
}

void exportMusic(KameWidget *window) {
    if (!QFileInfo(SourceFile::bgm).isFile()) {
        QMessageBox::information(window, QObject::tr("Export Music"), QObject::tr("There is no background music to export."));
        return;
    }
    QString bcstm = QObject::tr("BCSTM (*.bcstm)");
    QString wav = QObject::tr("WAV (*.wav)");
    QString filter = bcstm;
    QString path = QFileDialog::getSaveFileName(window, QObject::tr("Export Music"), "BGM.bcstm", bcstm + ";;" + wav, &filter);
    if (path.isEmpty() || QFileInfo(path) == QFileInfo(SourceFile::bgm)) {
        return;
    }
    QByteArray data;
    if (filter == wav || path.endsWith(".wav", Qt::CaseInsensitive)) {
        data = Audio::toWav(Audio::load(SourceFile::bgm));
    } else {
        QFile source(SourceFile::bgm);
        if (source.open(QIODevice::ReadOnly)) {
            data = source.readAll();
        }
    }
    QFile target(path);
    if (data.isEmpty() || !target.open(QIODevice::WriteOnly) || target.write(data) != data.size()) {
        QMessageBox::warning(window, QObject::tr("File Write Error"), QObject::tr("The file could not be exported."));
    }
}

void importSoundSet(KameWidget *window) {
    QString path = QFileDialog::getOpenFileName(window, QObject::tr("Import Sound Effect Set"), QString(), QObject::tr("Sound effect sets (*.bin)"));
    if (path.isEmpty()) {
        return;
    }
    QFile file(path);
    QList<QByteArray> sounds;
    if (file.open(QIODevice::ReadOnly) && file.size() < 4 * 1024 * 1024) {
        sounds = Packs::splitSounds(file.readAll());
    }
    QDir dir(QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/sound-sets/"
        + QString::number(QDateTime::currentMSecsSinceEpoch()));
    QMap<QString, QString> found;
    for (int i = 0; i < sounds.size(); i++) {
        if (sounds[i].isEmpty()) {
            continue;
        }
        dir.mkpath(".");
        QFile out(dir.filePath(Packs::slotNames()[i] + ".bcwav"));
        if (out.open(QIODevice::WriteOnly) && out.write(sounds[i]) == sounds[i].size()) {
            found[Packs::slotNames()[i]] = out.fileName();
        }
    }
    if (found.isEmpty()) {
        QMessageBox::warning(window, QObject::tr("Import Sound Effect Set"), QObject::tr("No sounds were found in that file."));
        return;
    }
    window->applyEdit([found]() {
        for (auto it = found.cbegin(); it != found.cend(); ++it) {
            SourceFile::sfxes[it.key()] = it.value();
        }
    });
    window->showPage(KameWidget::AUDIO);
}

void exportSoundSet(KameWidget *window) {
    QList<QByteArray> sounds;
    bool any = false;
    for (const QString &slot : Packs::slotNames()) {
        QFile file(SourceFile::sfxes.value(slot));
        QByteArray data = !file.fileName().isEmpty() && file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
        data = data.startsWith("CWAV") ? data : QByteArray();
        any = any || !data.isEmpty();
        sounds << data;
    }
    if (!any) {
        QMessageBox::information(window, QObject::tr("Export Sound Effects"), QObject::tr("The theme has no sound effects."));
        return;
    }
    QString path = QFileDialog::getSaveFileName(window, QObject::tr("Export Sound Effects"), "sounds.bin", QObject::tr("Sound effect sets (*.bin)"));
    if (path.isEmpty()) {
        return;
    }
    QByteArray block = Packs::joinSounds(sounds);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(block) != block.size()) {
        QMessageBox::warning(window, QObject::tr("File Write Error"), QObject::tr("The file could not be exported."));
    }
}

// ------------------------------------------------------------------ Eyedropper

// A full screen snapshot to click on.
class Eyedropper : public QWidget {
    public:
        Eyedropper(const QPixmap &shot, std::function<void(const QColor &)> picked)
                : QWidget(nullptr, Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool), _shot(shot), _picked(picked) {
            setAttribute(Qt::WA_DeleteOnClose);
            setWindowModality(Qt::ApplicationModal);
            setCursor(Qt::CrossCursor);
        }

    protected:
        void paintEvent(QPaintEvent *) override {
            QPainter p(this);
            p.drawPixmap(rect(), _shot);
        }
        void mousePressEvent(QMouseEvent *event) override {
            if (event->button() == Qt::LeftButton && !_shot.isNull()) {
                QPoint pixel(event->position().x() * _shot.width() / width(), event->position().y() * _shot.height() / height());
                _picked(_shot.toImage().pixelColor(qBound(0, pixel.x(), _shot.width() - 1), qBound(0, pixel.y(), _shot.height() - 1)));
            }
            close();
        }
        void keyPressEvent(QKeyEvent *event) override {
            if (event->key() == Qt::Key_Escape) {
                close();
            }
        }

    private:
        QPixmap _shot;
        std::function<void(const QColor &)> _picked;
};

void pickScreenColor(std::function<void(const QColor &)> picked) {
    QScreen *screen = QGuiApplication::screenAt(QCursor::pos());
    if (screen == nullptr) {
        screen = QGuiApplication::primaryScreen();
    }
    // On macOS other windows only appear once screen recording is allowed.
    QPixmap shot = screen->grabWindow(0);
    if (shot.isNull()) {
        return;
    }
    Eyedropper *dropper = new Eyedropper(shot, picked);
    dropper->setGeometry(screen->geometry());
    dropper->show();
    dropper->raise();
    dropper->activateWindow();
}

}
