// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include <QNetworkReply>

#include "librarypage.h"
#include "packs.h"
#include "themezerdialog.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

static const char *FOLDERS[] = {"wallpapers", "folders", "files-large", "files-small", "music", "sounds"};
static const char *PACK_RELEASE = "https://api.github.com/repos/BakuretsuBaka/Umami-3DS-Theme-Editor/releases/tags/library-pack";
static const char *PACK_ASSET = "library-pack.zip";

static QString packFolder() {
    return LibraryPage::root() + "/pack";
}

static QString importedFolder() {
    return LibraryPage::root() + "/imported";
}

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
                        << tr("Small file icons") << tr("Music") << tr("Sound effects") << tr("Sound effect sets"));
    _search = new QLineEdit();
    _search->setPlaceholderText(tr("Search..."));
    _search->setClearButtonEnabled(true);
    _list = new QListWidget();
    _list->setSelectionMode(QAbstractItemView::ExtendedSelection);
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

    QPushButton *pack = new QPushButton(tr("Resource Pack..."));
    pack->setToolTip(tr("Download or remove the ready-made textures, sounds and music."));
    QPushButton *importPack = new QPushButton(tr("Import .umamipack..."));
    QHBoxLayout *packs = new QHBoxLayout();
    packs->addWidget(pack);
    packs->addWidget(importPack);
    QPushButton *online = new QPushButton(tr("Search Themezer..."));
    packs->addWidget(online);
    connect(online, &QPushButton::clicked, this, [this]() {
        // Start the search on the kind of thing being browsed.
        static const Themezer::Search kinds[] = {Themezer::ALL, Themezer::FOLDERS, Themezer::ICONS, Themezer::ICONS,
            Themezer::MUSIC, Themezer::SOUNDS, Themezer::SOUNDS};
        ThemezerDialog(_window, ThemezerDialog::SEARCH, kinds[_category->currentIndex()]).exec();
        refresh();
    });
    connect(pack, &QPushButton::clicked, this, &LibraryPage::managePack);
    connect(importPack, &QPushButton::clicked, this, &LibraryPage::importPack);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(adding);
    layout->addLayout(packs);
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
    return filesOf(_list->currentItem()).value(0);
}

// Files of the selected entry; pairs and packs entries carry theirs in the item.
QStringList LibraryPage::filesOf(const QListWidgetItem *item) const {
    return item == nullptr ? QStringList() : item->data(Qt::UserRole).toStringList();
}

void LibraryPage::refresh() {
    int category = _category->currentIndex();
    _list->clear();
    auto add = [this, category](const QString &name, const QStringList &files, bool own) {
        if (!name.contains(_search->text(), Qt::CaseInsensitive)) {
            return;
        }
        QListWidgetItem *item = new QListWidgetItem(name, _list);
        item->setData(Qt::UserRole, files);
        item->setData(Qt::UserRole + 1, own);
        if (category < MUSIC) {
            item->setIcon(QIcon(files.first()));
        }
    };
    QDir dir(root() + "/" + FOLDERS[std::min<int>(category, SOUND)]);
    if (category < SOUND_SET) {
        const QFileInfoList files = dir.entryInfoList(QDir::Files, QDir::Name);
        for (const QFileInfo &info : files) {
            QString name = info.completeBaseName();
            add(name.left(name.lastIndexOf('_')), QStringList() << info.absoluteFilePath(), true);
        }
    }
    static const QMap<int, int> kinds = {{FOLDER, Packs::FOLDER_TEXTURE}, {FILE_LARGE, Packs::ICON_TEXTURE},
        {FILE_SMALL, Packs::ICON_TEXTURE}, {MUSIC, Packs::MUSIC}, {SOUND_SET, Packs::SOUND_SET}};
    for (const QString &folder : {importedFolder(), packFolder()}) {
        const QList<Packs::Item> items = Packs::read(folder);
        for (const Packs::Item &item : items) {
            if (kinds.value(category, -1) != item.kind) {
                continue;
            }
            // The small icon category shows the second file of an icon pair.
            QStringList files = category == FILE_SMALL ? QStringList() << item.files.value(1) : item.files;
            add(item.name, files, folder == importedFolder());
        }
    }
    _target->clear();
    switch (category) {
        case WALLPAPER_TOP_OR_BOTTOM: _target->addItems(QStringList() << tr("Top screen") << tr("Bottom screen")); break;
        case FOLDER: _target->addItems(QStringList() << tr("Closed folder") << tr("Open folder")); break;
        case SOUND: _target->addItems(Packs::slotNames()); break;
        case SOUND_SET: _target->addItems(QStringList() << tr("All sounds") << Packs::slotNames()); break;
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
    QListWidgetItem *entry = _list->currentItem();
    _remove->setEnabled(entry != nullptr && entry->data(Qt::UserRole + 1).toBool() && filesOf(entry).first().contains(root() + "/" + FOLDERS[std::min<int>(_category->currentIndex(), SOUND)]));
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

void LibraryPage::importPack() {
    QString path = QFileDialog::getOpenFileName(_window, tr("Import Resource Pack"), QString(), tr("Resource packs (*.umamipack *.zip)"));
    if (path.isEmpty()) {
        return;
    }
    QString error;
    QApplication::setOverrideCursor(Qt::WaitCursor);
    int added = Packs::install(path, importedFolder(), &error);
    QApplication::restoreOverrideCursor();
    if (added < 0) {
        QMessageBox::warning(_window, tr("Import Resource Pack"), error);
    } else {
        _window->statusBar()->showMessage(tr("Imported %n new item(s).", "", added), 6000);
    }
    refresh();
}

// Asks GitHub for the current pack, then downloads, checks and unpacks it.
void LibraryPage::managePack() {
    bool installed = QFile::exists(packFolder() + "/index.json");
    QMessageBox box(QMessageBox::Question, tr("Resource Pack"),
        installed ? tr("The resource pack is installed.") : tr("The resource pack has ready-made folder textures, icons, sound effects and music (about 175 MB). It is published with Umami 3DS Theme Editor."),
        QMessageBox::Cancel, _window);
    QPushButton *download = box.addButton(installed ? tr("Download Again") : tr("Download"), QMessageBox::AcceptRole);
    QPushButton *remove = installed ? box.addButton(tr("Remove Pack"), QMessageBox::DestructiveRole) : nullptr;
    box.exec();
    if (remove != nullptr && box.clickedButton() == remove) {
        QDir(packFolder()).removeRecursively();
        refresh();
        return;
    }
    if (box.clickedButton() != download) {
        return;
    }

    QNetworkAccessManager *network = new QNetworkAccessManager(this);
    QProgressDialog *progress = new QProgressDialog(tr("Looking for the resource pack..."), tr("Cancel"), 0, 100, _window);
    progress->setWindowModality(Qt::WindowModal);
    progress->setAutoClose(false);
    progress->setAutoReset(false);
    progress->setMinimumDuration(0);
    progress->setValue(0);
    auto finish = [this, network, progress](const QString &message) {
        progress->hide();
        progress->deleteLater();
        network->deleteLater();
        if (!message.isEmpty()) {
            QMessageBox::information(_window, tr("Resource Pack"), message);
        }
        refresh();
    };
    QNetworkRequest request{QUrl(PACK_RELEASE)};
    request.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
    QNetworkReply *info = network->get(request);
    connect(progress, &QProgressDialog::canceled, info, &QNetworkReply::abort);
    connect(info, &QNetworkReply::finished, this, [this, network, progress, info, finish]() {
        QUrl url;
        QString digest;
        const QJsonArray assets = QJsonDocument::fromJson(info->readAll()).object().value("assets").toArray();
        for (const QJsonValue &asset : assets) {
            if (asset.toObject().value("name").toString() == PACK_ASSET) {
                url = QUrl(asset.toObject().value("browser_download_url").toString());
                digest = asset.toObject().value("digest").toString();
            }
        }
        info->deleteLater();
        if (progress->wasCanceled()) {
            finish(QString());
            return;
        }
        // Without a checksum the download cannot be verified, so it is refused.
        if (url.scheme() != "https" || !digest.startsWith("sha256:")) {
            finish(tr("The resource pack could not be found."));
            return;
        }
        QDir().mkpath(root());
        QFile *file = new QFile(root() + "/pack.download", progress);
        if (!file->open(QIODevice::WriteOnly)) {
            finish(tr("The download could not be saved."));
            return;
        }
        QNetworkRequest request(url);
        request.setHeader(QNetworkRequest::UserAgentHeader, "KaijuEditor");
        QNetworkReply *reply = network->get(request);
        connect(progress, &QProgressDialog::canceled, reply, &QNetworkReply::abort);
        progress->setLabelText(tr("Downloading the resource pack..."));
        auto hash = std::make_shared<QCryptographicHash>(QCryptographicHash::Sha256);
        auto receive = [reply, file, hash]() {
            QByteArray chunk = reply->readAll();
            hash->addData(chunk);
            file->write(chunk);
        };
        connect(reply, &QNetworkReply::readyRead, this, receive);
        connect(reply, &QNetworkReply::downloadProgress, progress, [progress](qint64 done, qint64 total) {
            if (total > 0) {
                progress->setValue(static_cast<int>(done * 99 / total));
            }
        });
        connect(reply, &QNetworkReply::finished, this, [reply, file, hash, digest, receive, finish, progress]() {
            receive();
            reply->deleteLater();
            QString path = file->fileName();
            file->close();
            QString message;
            if (progress->wasCanceled()) {
                message.clear();
            } else if (reply->error() != QNetworkReply::NoError) {
                message = tr("The download failed: %1").arg(reply->errorString());
            } else if ("sha256:" + QString(hash->result().toHex()) != digest) {
                message = tr("The download is damaged (checksum mismatch). Please try again.");
            } else {
                progress->setLabelText(tr("Unpacking..."));
                QApplication::processEvents();
                // Unpack beside the old pack first, so a failure never destroys a working one.
                QString staging = packFolder() + ".new";
                QDir(staging).removeRecursively();
                QString error;
                int added = Packs::install(path, staging, &error);
                if (added < 0) {
                    message = error;
                } else {
                    QDir(packFolder()).removeRecursively();
                    QDir().rename(staging, packFolder());
                    message = tr("Installed %n item(s).", "", added);
                }
                QDir(staging).removeRecursively();
            }
            QFile::remove(path);
            finish(message);
        });
    });
}

// One file is copied as it is; pairs, sets, music and several entries can be written as a .umamipack.
void LibraryPage::exportItem() {
    int category = _category->currentIndex();
    const QList<QListWidgetItem*> chosen = _list->selectedItems();
    if (chosen.isEmpty()) {
        return;
    }
    QString path = selected();
    QString name = _list->currentItem()->text();
    QString single = tr("Single file (*.%1)").arg(QFileInfo(path).suffix());
    QString pack = tr("Resource pack (*.umamipack)");
    bool packable = category != WALLPAPER_TOP_OR_BOTTOM && category != SOUND;
    bool canCopy = chosen.size() == 1 && filesOf(chosen.first()).size() == 1;
    QStringList filters;
    if (canCopy) {
        filters << single;
    }
    if (packable) {
        filters << pack;
    }
    if (filters.isEmpty()) {
        _window->statusBar()->showMessage(tr("Select one item to export it."), 5000);
        return;
    }
    QString filter = filters.first();
    QString target = QFileDialog::getSaveFileName(_window, tr("Export"), name + (canCopy ? "." + QFileInfo(path).suffix() : ".umamipack"), filters.join(";;"), &filter);
    if (target.isEmpty() || target == path) {
        return;
    }
    if (target.endsWith(".umamipack")) {
        static const QMap<int, int> kinds = {{FOLDER, Packs::FOLDER_TEXTURE}, {FILE_LARGE, Packs::ICON_TEXTURE},
            {FILE_SMALL, Packs::ICON_TEXTURE}, {MUSIC, Packs::MUSIC}, {SOUND_SET, Packs::SOUND_SET}};
        QList<Packs::Item> items;
        for (QListWidgetItem *entry : chosen) {
            Packs::Item item;
            item.name = entry->text();
            item.kind = kinds.value(category);
            item.files = filesOf(entry);
            // A single folder image serves as both states.
            if (category == FOLDER && item.files.size() == 1) {
                item.files << item.files.first();
            }
            if ((category == FILE_LARGE || category == FILE_SMALL) && item.files.size() < 2) {
                QMessageBox::information(_window, tr("Export"), tr("A pack stores file icons as a large and small pair, so a single icon can only be exported as a file."));
                return;
            }
            items << item;
        }
        QString error;
        if (!Packs::write(items, target, &error)) {
            QMessageBox::warning(_window, tr("Export"), error);
        }
        return;
    }
    QFile::remove(target);
    if (!QFile::copy(path, target)) {
        QMessageBox::warning(_window, tr("File Write Error"), tr("The file could not be exported."));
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
    QStringList files = filesOf(_list->currentItem());
    files[0] = path;
    // A folder pair recolors both images and applies both.
    if (category == FOLDER && files.size() == 2 && path != selected()) {
        QString open = path + ".open.png";
        recolor(QImage(files[1]), _hue->value(), _saturation->value(), _brightness->value()).save(open, "PNG");
        files[1] = open;
    }
    if (category == SOUND_SET) {
        // Unpack the set into single sounds the theme can point at.
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }
        const QList<QByteArray> sounds = Packs::splitSounds(file.readAll());
        QString folder = root() + "/sets/" + QFileInfo(path).completeBaseName();
        QDir().mkpath(folder);
        files.clear();
        for (int i = 0; i < sounds.size(); i++) {
            QString out = sounds[i].isEmpty() ? QString() : folder + "/" + Packs::slotNames()[i] + ".bcwav";
            if (!out.isEmpty()) {
                QFile sound(out);
                if (!sound.open(QIODevice::WriteOnly) || sound.write(sounds[i]) != sounds[i].size()) {
                    out.clear();
                }
            }
            files << out;
        }
        if (target > 0 && files[target - 1].isEmpty()) {
            _window->statusBar()->showMessage(tr("This set has no sound for that slot."), 5000);
            return;
        }
    }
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
            case FOLDER:
                if (files.size() == 2) {
                    SourceFile::foldericons = files;
                } else {
                    SourceFile::foldericons[target] = path;
                }
                break;
            case FILE_LARGE:
                SourceFile::fileicons[0] = path;
                if (files.size() == 2) {
                    SourceFile::fileicons[1] = files[1];
                }
                break;
            case FILE_SMALL: SourceFile::fileicons[1] = path; break;
            case MUSIC: SourceFile::bgm = path; break;
            case SOUND: SourceFile::sfxes[slot] = path; break;
            case SOUND_SET:
                for (int i = 0; i < files.size(); i++) {
                    if (!files[i].isEmpty() && (target == 0 || target == i + 1)) {
                        SourceFile::sfxes[Packs::slotNames()[i]] = files[i];
                    }
                }
                break;
        }
    });
    _window->statusBar()->showMessage(tr("Applied to the theme. Use Undo to revert."), 4000);
}
