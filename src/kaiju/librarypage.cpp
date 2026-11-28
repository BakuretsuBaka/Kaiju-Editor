// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include "librarypage.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

static const char *FOLDERS[] = {"wallpapers", "folders", "files-large", "files-small", "music", "sounds"};

QString LibraryPage::root() {
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/library";
}

int LibraryPage::categoryOf(const QString &path) {
    QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == "bcstm") {
        return MUSIC;
    }
    if (suffix == "bcwav") {
        return SOUND;
    }
    if (suffix != "png" && suffix != "jpg" && suffix != "jpeg") {
        return -1;
    }
    QSize size = QImageReader(path).size();
    if (size == QSize(512, 256) || size == QSize(1024, 256)) {
        return WALLPAPER_TOP_OR_BOTTOM;
    }
    if (size == QSize(128, 64)) {
        return FOLDER;
    }
    if (size == QSize(64, 128)) {
        return FILE_LARGE;
    }
    if (size == QSize(32, 64)) {
        return FILE_SMALL;
    }
    return -1;
}

bool LibraryPage::store(const QString &path) {
    int category = categoryOf(path);
    QFile file(path);
    if (category < 0 || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    QByteArray data = file.readAll();
    QString hash = QCryptographicHash::hash(data, QCryptographicHash::Sha1).toHex().left(8);
    QDir dir(root() + "/" + FOLDERS[category]);
    dir.mkpath(".");
    if (!dir.entryList(QStringList() << "*_" + hash + ".*", QDir::Files).isEmpty()) {
        return false;
    }
    QFileInfo info(path);
    QString base = info.completeBaseName();
    base.remove(".rgb565");
    // Names like "body" are meaningless on their own, so keep the theme's folder name too.
    QString name = info.dir().dirName() + " - " + base;
    QFile target(dir.filePath(name.left(80) + "_" + hash + "." + info.suffix().toLower()));
    return target.open(QIODevice::WriteOnly) && target.write(data) == data.size();
}

QImage LibraryPage::recolor(const QImage &source, int hue, int saturation, int brightness) {
    QImage image = source.convertToFormat(QImage::Format_ARGB32);
    if (hue == 0 && saturation == 100 && brightness == 100) {
        return image;
    }
    for (int y = 0; y < image.height(); y++) {
        QRgb *line = reinterpret_cast<QRgb*>(image.scanLine(y));
        for (int x = 0; x < image.width(); x++) {
            QColor c = QColor::fromRgba(line[x]);
            int h = c.hsvHue() < 0 ? -1 : (c.hsvHue() + hue + 360) % 360;
            QColor out = QColor::fromHsv(h, qBound(0, c.hsvSaturation() * saturation / 100, 255),
                                         qBound(0, c.value() * brightness / 100, 255), c.alpha());
            line[x] = out.rgba();
        }
    }
    return image;
}

LibraryPage::LibraryPage(KameWidget *window) : _window(window) {
    _category = new QComboBox();
    _category->addItems(QStringList() << tr("Wallpapers") << tr("Folder textures") << tr("Large file icons")
                        << tr("Small file icons") << tr("Music") << tr("Sound effects"));
    _search = new QLineEdit();
    _search->setPlaceholderText(tr("Search..."));
    _search->setClearButtonEnabled(true);
    _list = new QListWidget();
    _list->setMinimumHeight(200);
    _list->setIconSize(QSize(64, 48));
    _preview = new QLabel();
    _preview->setAlignment(Qt::AlignCenter);
    _preview->setMinimumHeight(110);

    _recolor = new QWidget();
    QFormLayout *sliders = new QFormLayout(_recolor);
    sliders->setContentsMargins(0, 0, 0, 0);
    auto slider = [this, sliders](const QString &name, int low, int high, int value) {
        QSlider *s = new QSlider(Qt::Horizontal);
        s->setRange(low, high);
        s->setValue(value);
        sliders->addRow(name, s);
        connect(s, &QSlider::valueChanged, this, &LibraryPage::updatePreview);
        return s;
    };
    _hue = slider(tr("Hue"), -180, 180, 0);
    _saturation = slider(tr("Saturation"), 0, 200, 100);
    _brightness = slider(tr("Brightness"), 0, 200, 100);

    _target = new QComboBox();
    _apply = new QPushButton(tr("Use in Theme"));
    _export = new QPushButton(tr("Export..."));
    _remove = new QPushButton(tr("Remove"));
    QPushButton *add = new QPushButton(tr("Add Files..."));
    QPushButton *folder = new QPushButton(tr("Add Folder..."));
    QPushButton *current = new QPushButton(tr("Add Open Theme"));
    current->setToolTip(tr("Copies the textures and sounds of the open theme into the library."));

    QHBoxLayout *adding = new QHBoxLayout();
    adding->addWidget(add);
    adding->addWidget(folder);
    adding->addWidget(current);
    QHBoxLayout *item = new QHBoxLayout();
    item->addWidget(_target, 1);
    item->addWidget(_apply);
    QHBoxLayout *manage = new QHBoxLayout();
    manage->addStretch();
    manage->addWidget(_export);
    manage->addWidget(_remove);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(adding);
    layout->addWidget(_category);
    layout->addWidget(_search);
    layout->addWidget(_list, 1);
    layout->addWidget(_preview);
    layout->addWidget(_recolor);
    layout->addLayout(item);
    layout->addLayout(manage);

    connect(add, &QPushButton::clicked, this, &LibraryPage::addFiles);
    connect(folder, &QPushButton::clicked, this, &LibraryPage::addFolder);
    connect(current, &QPushButton::clicked, this, &LibraryPage::addTheme);
    connect(_apply, &QPushButton::clicked, this, &LibraryPage::apply);
    connect(_export, &QPushButton::clicked, this, &LibraryPage::exportItem);
    connect(_remove, &QPushButton::clicked, this, &LibraryPage::removeItem);
    connect(_category, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LibraryPage::refresh);
    connect(_search, &QLineEdit::textChanged, this, &LibraryPage::refresh);
    connect(_list, &QListWidget::currentRowChanged, this, [this]() {
        for (QSlider *s : {_saturation, _brightness}) {
            QSignalBlocker blocker(s);
            s->setValue(100);
        }
        QSignalBlocker blocker(_hue);
        _hue->setValue(0);
        updatePreview();
    });
    connect(_list, &QListWidget::itemDoubleClicked, this, &LibraryPage::apply);
    refresh();
}

QString LibraryPage::selected() const {
    QListWidgetItem *item = _list->currentItem();
    return item == nullptr ? QString() : item->data(Qt::UserRole).toString();
}

void LibraryPage::refresh() {
    int category = _category->currentIndex();
    _list->clear();
    QDir dir(root() + "/" + FOLDERS[category]);
    const QFileInfoList files = dir.entryInfoList(QDir::Files, QDir::Name);
    for (const QFileInfo &info : files) {
        QString name = info.completeBaseName();
        name = name.left(name.lastIndexOf('_'));
        if (!name.contains(_search->text(), Qt::CaseInsensitive)) {
            continue;
        }
        QListWidgetItem *item = new QListWidgetItem(name, _list);
        item->setData(Qt::UserRole, info.absoluteFilePath());
        if (category < MUSIC) {
            item->setIcon(QIcon(info.absoluteFilePath()));
        }
    }
    _target->clear();
    switch (category) {
        case WALLPAPER_TOP_OR_BOTTOM: _target->addItems(QStringList() << tr("Top screen") << tr("Bottom screen")); break;
        case FOLDER: _target->addItems(QStringList() << tr("Closed folder") << tr("Open folder")); break;
        case SOUND: _target->addItems(QStringList() << "cursor" << "launch" << "folder" << "close" << "frame0" << "frame1" << "frame2" << "resume"); break;
        default: break;
    }
    _target->setVisible(_target->count() > 0);
    _preview->setVisible(category < MUSIC);
    updatePreview();
}

void LibraryPage::updatePreview() {
    QString path = selected();
    _apply->setEnabled(!path.isEmpty());
    _export->setEnabled(!path.isEmpty());
    _remove->setEnabled(!path.isEmpty());
    _recolor->setVisible(!path.isEmpty() && _category->currentIndex() < MUSIC);
    if (path.isEmpty() || _category->currentIndex() >= MUSIC) {
        _preview->setPixmap(QPixmap());
        _preview->setText(_list->count() == 0 ? tr("Nothing here yet. Add files, a folder, or the open theme.") : QString());
        return;
    }
    QImage image = recolor(QImage(path), _hue->value(), _saturation->value(), _brightness->value());
    _preview->setPixmap(QPixmap::fromImage(image.scaled(360, 128, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
}

void LibraryPage::addFiles() {
    const QStringList files = QFileDialog::getOpenFileNames(_window, tr("Add to Library"), QString(),
        tr("Textures and sounds (*.png *.jpg *.jpeg *.bcstm *.bcwav)"));
    int added = 0;
    for (const QString &file : files) {
        added += store(file) ? 1 : 0;
    }
    if (!files.isEmpty()) {
        _window->statusBar()->showMessage(tr("Added %1 of %2 files (duplicates and unsupported sizes are skipped).").arg(added).arg(files.size()), 6000);
        refresh();
    }
}

void LibraryPage::addFolder() {
    QString folder = QFileDialog::getExistingDirectory(_window, tr("Add Themes Folder to Library"));
    if (folder.isEmpty()) {
        return;
    }
    QApplication::setOverrideCursor(Qt::WaitCursor);
    int added = 0;
    QDirIterator it(folder, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        added += store(it.next()) ? 1 : 0;
    }
    QApplication::restoreOverrideCursor();
    _window->statusBar()->showMessage(tr("Added %n item(s) to the library.", "", added), 6000);
    refresh();
}

void LibraryPage::addTheme() {
    QStringList files;
    files << SourceFile::toptexture[0] << SourceFile::toptexture[1] << SourceFile::bottomtexture
          << SourceFile::foldericons << SourceFile::fileicons << SourceFile::bgm << SourceFile::sfxes.values();
    int added = 0;
    for (const QString &file : files) {
        if (QFileInfo(file).isFile()) {
            added += store(file) ? 1 : 0;
        }
    }
    _window->statusBar()->showMessage(tr("Added %n item(s) from the open theme.", "", added), 6000);
    refresh();
}

void LibraryPage::exportItem() {
    QString path = selected();
    QString name = _list->currentItem()->text() + "." + QFileInfo(path).suffix();
    QString target = QFileDialog::getSaveFileName(_window, tr("Export"), name);
    if (!target.isEmpty() && target != path) {
        QFile::remove(target);
        if (!QFile::copy(path, target)) {
            QMessageBox::warning(_window, tr("File Write Error"), tr("The file could not be exported."));
        }
    }
}

void LibraryPage::removeItem() {
    QString path = selected();
    if (QMessageBox::question(_window, tr("Remove from Library"),
            tr("Remove \"%1\" from the library? Themes that use this library file will report it as missing.").arg(_list->currentItem()->text())) == QMessageBox::Yes) {
        QFile::remove(path);
        refresh();
    }
}

void LibraryPage::apply() {
    QString path = selected();
    if (path.isEmpty()) {
        return;
    }
    int category = _category->currentIndex();
    if (category < MUSIC && (_hue->value() != 0 || _saturation->value() != 100 || _brightness->value() != 100)) {
        QDir dir(root() + "/recolored");
        dir.mkpath(".");
        QString copy = dir.filePath(QString("%1_%2_%3_%4.png").arg(QFileInfo(path).completeBaseName())
            .arg(_hue->value()).arg(_saturation->value()).arg(_brightness->value()));
        if (!recolor(QImage(path), _hue->value(), _saturation->value(), _brightness->value()).save(copy, "PNG")) {
            QMessageBox::warning(_window, tr("File Write Error"), tr("The recolored texture could not be saved."));
            return;
        }
        path = copy;
    }
    int target = _target->currentIndex();
    QString slot = _target->currentText();
    QSize size = category < MUSIC ? QImageReader(path).size() : QSize();
    _window->applyEdit([=]() {
        switch (category) {
            case WALLPAPER_TOP_OR_BOTTOM: {
                int frame = size.width() > 512 ? 1 : 0;
                if (target == 0) {
                    SourceFile::topdraw = 3;
                    SourceFile::topframe = frame;
                    SourceFile::toptexture[frame] = path;
                } else {
                    SourceFile::bottomdraw = 2;
                    SourceFile::bottomframe = frame;
                    SourceFile::bottomtexture[frame] = path;
                }
                break;
            }
            case FOLDER: SourceFile::foldericons[target] = path; break;
            case FILE_LARGE: SourceFile::fileicons[0] = path; break;
            case FILE_SMALL: SourceFile::fileicons[1] = path; break;
            case MUSIC: SourceFile::bgm = path; break;
            case SOUND: SourceFile::sfxes[slot] = path; break;
        }
    });
    _window->statusBar()->showMessage(tr("Applied to the theme. Use Undo to revert."), 4000);
}
