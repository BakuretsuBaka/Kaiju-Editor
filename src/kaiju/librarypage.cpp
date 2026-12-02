// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include <QNetworkReply>
#include <QThread>
#include <memory>

#include "librarypage.h"
#include "../dock/settingswidget.h"
#include "packs.h"
#include "../kametools.h"
#include "../preview/adpcmplayer.h"
#include "themezerdialog.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

// Where each category keeps its files. Large and small file icons stay in their own folders
// (they had separate tabs before), so existing libraries keep working.
static const char *FOLDERS[] = {"wallpapers", "folders", "files-large", "music", "sounds", "sound-sets"};
static const char *SMALL_ICONS = "files-small";
static const QSize SMALL_ICON_SIZE(32, 64);

// The folders a category's own files are kept in.
static QStringList foldersOf(int category) {
    QStringList folders = {LibraryPage::root() + "/" + FOLDERS[category]};
    if (category == LibraryPage::FILE_ICON) {
        folders << LibraryPage::root() + "/" + SMALL_ICONS;
    }
    return folders;
}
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
    if (suffix == "bin") {
        // Sound effect sets share the extension with theme bodies; look inside.
        QFile file(path);
        if (file.size() < 1024 * 1024 && file.open(QIODevice::ReadOnly) && !QFileInfo(path).fileName().startsWith("body", Qt::CaseInsensitive)) {
            for (const QByteArray &sound : Packs::splitSounds(file.readAll())) {
                if (!sound.isEmpty()) {
                    return SOUND_SET;
                }
            }
        }
        return -1;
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
    if (size == QSize(64, 128) || size == SMALL_ICON_SIZE) {
        return FILE_ICON;
    }
    return -1;
}

bool LibraryPage::store(const QString &path, QString *stored) {
    int category = categoryOf(path);
    QFile file(path);
    if (category < 0 || category >= SOUND_SET + 1 || !file.open(QIODevice::ReadOnly)) {
        return false;
    }
    QByteArray data = file.readAll();
    QString hash = QCryptographicHash::hash(data, QCryptographicHash::Sha1).toHex().left(8);
    const bool small = category == FILE_ICON && QImageReader(path).size() == SMALL_ICON_SIZE;
    QDir dir(root() + "/" + (small ? SMALL_ICONS : FOLDERS[category]));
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
    if (stored != nullptr) {
        *stored = target.fileName();
    }
    return target.open(QIODevice::WriteOnly) && target.write(data) == data.size();
}

QImage LibraryPage::recolor(const QImage &source, int hue, int saturation, int brightness, int onlyHue) {
    QImage image = source.convertToFormat(QImage::Format_ARGB32);
    if (hue == 0 && saturation == 100 && brightness == 100) {
        return image;
    }
    for (int y = 0; y < image.height(); y++) {
        QRgb *line = reinterpret_cast<QRgb*>(image.scanLine(y));
        for (int x = 0; x < image.width(); x++) {
            QColor c = QColor::fromRgba(line[x]);
            if (onlyHue >= 0) {
                int distance = std::abs(c.hsvHue() - onlyHue);
                if (c.hsvHue() < 0 || std::min(distance, 360 - distance) > 30) {
                    continue;
                }
            }
            int h = c.hsvHue() < 0 ? -1 : (c.hsvHue() + hue + 360) % 360;
            QColor out = QColor::fromHsv(h, qBound(0, c.hsvSaturation() * saturation / 100, 255),
                                         qBound(0, c.value() * brightness / 100, 255), c.alpha());
            line[x] = out.rgba();
        }
    }
    return image;
}

// The most common strong hue of an image, or -1 for a gray one.
static int mainHue(const QImage &image) {
    int bins[36] = {0};
    for (int y = 0; y < image.height(); y++) {
        for (int x = 0; x < image.width(); x++) {
            QColor c = image.pixelColor(x, y);
            if (c.alpha() > 128 && c.hsvSaturation() > 40 && c.value() > 40) {
                bins[c.hsvHue() / 10 % 36]++;
            }
        }
    }
    int best = 0;
    for (int i = 1; i < 36; i++) {
        if (bins[i] > bins[best]) {
            best = i;
        }
    }
    return bins[best] > 0 ? best * 10 + 5 : -1;
}

// The pack entry kind shown in a category, or -1.
static int packKind(int category) {
    static const QMap<int, int> kinds = {{LibraryPage::FOLDER, Packs::FOLDER_TEXTURE}, {LibraryPage::FILE_ICON, Packs::ICON_TEXTURE},
        {LibraryPage::MUSIC, Packs::MUSIC}, {LibraryPage::SOUND_SET, Packs::SOUND_SET}};
    return kinds.value(category, -1);
}

// The one click colors offered next to a texture.
static const QList<QColor> &variationColors() {
    static const QList<QColor> colors = {QColor("#e23b3b"), QColor("#f08c28"), QColor("#f2d22e"), QColor("#43b649"),
        QColor("#2bbfbf"), QColor("#3877e0"), QColor("#8e52d6"), QColor("#e04fa0")};
    return colors;
}

LibraryPage::LibraryPage(KameWidget *window) : _window(window) {
    _targetHue = -1;
    _tools = nullptr;
    _player = new AdpcmPlayer(this);
    _player->hide();
    // Turns Stop back into Listen when a sound ends by itself.
    _playback = new QTimer(this);
    _playback->setInterval(150);
    connect(_playback, &QTimer::timeout, this, [this]() {
        if (!_player->isPlaying()) {
            stopListening();
        }
    });

    // Categories across the top, with importing and exporting beside them.
    _category = new QTabBar();
    _category->setObjectName("category");
    _category->setExpanding(false);
    _category->setUsesScrollButtons(true);
    _category->setDrawBase(false);
    for (int i = 0; i < CATEGORIES; i++) {
        _category->addTab(QString());
    }

    QMenu *importing = new QMenu(this);
    importing->addAction(tr("Add Files..."), this, &LibraryPage::addFiles);
    importing->addAction(tr("Add Folder..."), this, &LibraryPage::addFolder);
    QAction *current = importing->addAction(tr("Add Open Theme"), this, &LibraryPage::addTheme);
    current->setToolTip(tr("Copies the textures and sounds of the open theme into the library."));
    importing->setToolTipsVisible(true);
    importing->addSeparator();
    importing->addAction(tr("Import .umamipack..."), this, &LibraryPage::importPack);
    importing->addAction(tr("Resource Pack..."), this, &LibraryPage::managePack);
    importing->addSeparator();
    importing->addAction(tr("Search Themezer..."), this, [this]() {
        // Start the search on the kind of thing being browsed.
        static const Themezer::Search kinds[] = {Themezer::ALL, Themezer::FOLDERS, Themezer::ICONS,
            Themezer::MUSIC, Themezer::SOUNDS, Themezer::SOUNDS};
        ThemezerDialog(_window, ThemezerDialog::SEARCH, kinds[_category->currentIndex()]).exec();
        refresh();
    });
    QPushButton *importButton = new QPushButton(tr("Import"));
    importButton->setObjectName("menu");
    importButton->setMenu(importing);

    QMenu *exporting = new QMenu(this);
    _export = exporting->addAction(tr("Export..."), this, &LibraryPage::exportItem);
    _remove = exporting->addAction(tr("Remove"), this, &LibraryPage::removeItem);
    exporting->addSeparator();
    exporting->addAction(tr("Free Up Space..."), this, &LibraryPage::freeUpSpace);
    QPushButton *exportButton = new QPushButton(tr("Export"));
    exportButton->setObjectName("menu");
    exportButton->setMenu(exporting);

    QHBoxLayout *header = new QHBoxLayout();
    header->addWidget(_category, 1);
    header->addWidget(importButton);
    header->addWidget(exportButton);

    // The list on the left.
    _show = new QComboBox();
    _show->addItems(QStringList() << tr("Show: all") << tr("Show: resource pack") << tr("Show: my imports"));
    _search = new QLineEdit();
    _search->setPlaceholderText(tr("Search..."));
    _search->setClearButtonEnabled(true);
    _list = new QListWidget();
    _list->setSelectionMode(QAbstractItemView::ExtendedSelection);
    _list->setIconSize(QSize(80, 56));
    QWidget *browse = new QWidget();
    browse->setFixedWidth(320);
    QVBoxLayout *browseLayout = new QVBoxLayout(browse);
    browseLayout->setContentsMargins(0, 0, 0, 0);
    browseLayout->addWidget(_show);
    browseLayout->addWidget(_search);
    browseLayout->addWidget(_list, 1);

    // The chosen item on the right.
    _title = new QLabel();
    _title->setObjectName("libraryTitle");
    _title->setWordWrap(true);
    _preview = new QLabel();
    _preview->setAlignment(Qt::AlignCenter);
    _second = new QLabel();
    _second->setAlignment(Qt::AlignCenter);
    QHBoxLayout *pictures = new QHBoxLayout();
    pictures->addWidget(_preview);
    pictures->addWidget(_second);
    pictures->addStretch();

    _recolor = new QWidget();
    _recolor->setMaximumWidth(640);
    QVBoxLayout *recoloring = new QVBoxLayout(_recolor);
    recoloring->setContentsMargins(0, 0, 0, 0);
    recoloring->addWidget(new QLabel(tr("Color variations")));
    QHBoxLayout *variations = new QHBoxLayout();
    for (const QColor &color : variationColors()) {
        QPushButton *swatch = new QPushButton();
        swatch->setIconSize(QSize(48, 36));
        swatch->setFixedSize(58, 46);
        swatch->setObjectName("variation");
        swatch->setToolTip(tr("Color variation"));
        connect(swatch, &QPushButton::clicked, this, [this, color]() { applyVariation(color); });
        variations->addWidget(swatch);
        _variations << swatch;
    }
    variations->addStretch();
    recoloring->addLayout(variations);
    QFormLayout *sliders = new QFormLayout();
    sliders->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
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
    recoloring->addLayout(sliders);

    _actions = new QWidget();
    new QVBoxLayout(_actions);
    _actions->layout()->setContentsMargins(0, 0, 0, 0);

    QWidget *detail = new QWidget();
    QVBoxLayout *detailLayout = new QVBoxLayout(detail);
    detailLayout->setContentsMargins(12, 0, 0, 0);
    detailLayout->setSpacing(10);
    detailLayout->addWidget(_title);
    detailLayout->addLayout(pictures);
    detailLayout->addWidget(_actions);
    detailLayout->addWidget(_recolor);
    detailLayout->addStretch();

    QHBoxLayout *body = new QHBoxLayout();
    body->addWidget(browse);
    body->addWidget(detail, 1);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(header);
    layout->addLayout(body, 1);

    _preview->setToolTip(tr("Click a color in the picture to change only that color."));
    _preview->installEventFilter(this);

    connect(_show, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &LibraryPage::refresh);
    connect(_category, &QTabBar::currentChanged, this, &LibraryPage::refresh);
    connect(_search, &QLineEdit::textChanged, this, &LibraryPage::refresh);
    connect(_list, &QListWidget::currentRowChanged, this, [this]() {
        stopListening();
        for (QSlider *s : {_saturation, _brightness}) {
            QSignalBlocker blocker(s);
            s->setValue(100);
        }
        QSignalBlocker blocker(_hue);
        _hue->setValue(0);
        _targetHue = -1;
        updatePreview();
        showActions();
    });
    // A double click uses the first of the offered places.
    connect(_list, &QListWidget::itemDoubleClicked, this, [this]() { apply(0); });
    refresh();
}

QString LibraryPage::selected() const {
    return filesOf(_list->currentItem()).value(0);
}

// Files of the selected entry; pairs and packs entries carry theirs in the item.
QStringList LibraryPage::filesOf(const QListWidgetItem *item) const {
    return item == nullptr ? QStringList() : item->data(Qt::UserRole).toStringList();
}

// How many entries each category holds, whatever is filtered out at the moment.
void LibraryPage::updateCounts() {
    const QStringList names = {tr("Wallpapers"), tr("Folder textures"), tr("File icons"), tr("Music"), tr("Sound effects"), tr("Sound effect sets")};
    QList<Packs::Item> packed = Packs::read(importedFolder());
    packed += Packs::read(packFolder());
    for (int category = 0; category < CATEGORIES; category++) {
        int count = 0;
        for (const QString &folder : foldersOf(category)) {
            count += QDir(folder).entryList(QDir::Files).size();
        }
        for (const Packs::Item &item : packed) {
            count += packKind(category) == item.kind ? 1 : 0;
        }
        _category->setTabText(category, QString("%1 (%2)").arg(names[category]).arg(count));
    }
}

void LibraryPage::refresh() {
    int category = _category->currentIndex();
    _list->clear();
    auto add = [this, category](const QString &name, const QStringList &files, bool own) {
        if (!name.contains(_search->text(), Qt::CaseInsensitive) || (_show->currentIndex() == 1 && own) || (_show->currentIndex() == 2 && !own)) {
            return;
        }
        QListWidgetItem *item = new QListWidgetItem(name, _list);
        item->setData(Qt::UserRole, files);
        item->setData(Qt::UserRole + 1, own);
        if (category < MUSIC) {
            // The same picture when selected, or the highlight would tint the texture.
            QIcon icon(files.first());
            icon.addFile(files.first(), QSize(), QIcon::Selected);
            item->setIcon(icon);
        }
    };
    for (const QString &folder : foldersOf(category)) {
        const QFileInfoList files = QDir(folder).entryInfoList(QDir::Files, QDir::Name);
        for (const QFileInfo &info : files) {
            QString name = info.completeBaseName();
            add(name.left(name.lastIndexOf('_')), QStringList() << info.absoluteFilePath(), true);
        }
    }
    for (const QString &folder : {importedFolder(), packFolder()}) {
        const QList<Packs::Item> items = Packs::read(folder);
        for (const Packs::Item &item : items) {
            if (packKind(category) != item.kind) {
                continue;
            }
            add(item.name, item.files, folder == importedFolder());
        }
    }
    updateCounts();
    // Show something straight away instead of an empty right hand side.
    if (_list->count() > 0) {
        _list->setCurrentRow(0);
    }
    updatePreview();
    showActions();
}

// A picture sized for the detail view; small textures are enlarged with sharp pixels.
static QPixmap enlarged(const QImage &image) {
    if (image.isNull()) {
        return QPixmap();
    }
    const bool small = image.width() <= 128 && image.height() <= 128;
    const QSize bounds = small ? image.size() * 2 : QSize(420, 220);
    return QPixmap::fromImage(image.scaled(bounds, Qt::KeepAspectRatio, small ? Qt::FastTransformation : Qt::SmoothTransformation));
}

void LibraryPage::updatePreview() {
    const QString path = selected();
    const int category = _category->currentIndex();
    const bool picture = !path.isEmpty() && category < MUSIC;
    QListWidgetItem *entry = _list->currentItem();
    _export->setEnabled(!path.isEmpty());
    bool removable = !path.isEmpty() && entry->data(Qt::UserRole + 1).toBool();
    bool inLibrary = false;
    for (const QString &folder : foldersOf(category)) {
        inLibrary = inLibrary || path.startsWith(folder + "/");
    }
    _remove->setEnabled(removable && inLibrary);
    _recolor->setVisible(picture);
    _title->setText(path.isEmpty() ? QString() : entry->text());
    _second->setVisible(false);
    if (!picture) {
        // Wrapping suits the message but would flatten a picture to nothing.
        _preview->setWordWrap(true);
        _preview->setPixmap(QPixmap());
        _preview->setText(_list->count() == 0 ? tr("Nothing here yet. Add files, a folder, or the open theme.") : QString());
        _preview->setVisible(_list->count() == 0);
        return;
    }
    _preview->setVisible(true);
    _preview->setWordWrap(false);
    auto adjusted = [this](const QImage &image) { return recolor(image, _hue->value(), _saturation->value(), _brightness->value(), _targetHue); };
    const QImage source(path);
    _preview->setPixmap(enlarged(adjusted(source)));
    // Pairs, such as the closed and open folder, show both.
    const QStringList files = filesOf(entry);
    if (files.size() == 2) {
        _second->setPixmap(enlarged(adjusted(QImage(files[1]))));
        _second->setVisible(true);
    }
    const QImage thumbnail = source.scaled(48, 36, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    const int from = _targetHue >= 0 ? _targetHue : mainHue(thumbnail);
    for (int i = 0; i < _variations.size(); i++) {
        const int shift = from < 0 ? 0 : (variationColors()[i].hsvHue() - from + 540) % 360 - 180;
        _variations[i]->setIcon(QIcon(QPixmap::fromImage(recolor(thumbnail, shift, 100, 100, _targetHue))));
    }
}

void LibraryPage::addFiles() {
    const QStringList files = QFileDialog::getOpenFileNames(_window, tr("Add to Library"), QString(),
        tr("Textures and sounds (*.png *.jpg *.jpeg *.bcstm *.bcwav *.bin)"));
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
    QStringList themes;
    QDirIterator it(folder, QDir::Files, QDirIterator::Subdirectories);
    while (it.hasNext()) {
        QString path = it.next();
        if (path.endsWith(".zip", Qt::CaseInsensitive)) {
            themes << path;
        } else if (QFileInfo(path).fileName().compare("body_lz.bin", Qt::CaseInsensitive) == 0) {
            themes << QFileInfo(path).path();
        } else {
            added += store(path) ? 1 : 0;
        }
    }
    QApplication::restoreOverrideCursor();
    importThemes(themes, added);
}

// Unpacks theme ZIPs and theme folders one after another with kame-tools.
void LibraryPage::importThemes(QStringList themes, int added) {
    if (themes.isEmpty()) {
        setEnabled(true);
        _window->statusBar()->showMessage(tr("Added %n item(s) to the library.", "", added), 6000);
        refresh();
        return;
    }
    setEnabled(false);
    _window->statusBar()->showMessage(tr("Unpacking themes: %1 left").arg(themes.size()));
    QString theme = themes.takeFirst();
    QString output = SettingsWidget::tempFolder() + "/library/" + QFileInfo(theme).completeBaseName();
    QDir(output).removeRecursively();
    QDir().mkpath(output);
    delete _tools;
    _tools = new KameTools(this);
    auto next = [this, themes, added, output](bool success) {
        int count = added;
        QDirIterator it(output, QDir::Files, QDirIterator::Subdirectories);
        while (success && it.hasNext()) {
            count += store(it.next()) ? 1 : 0;
        }
        QDir(output).removeRecursively();
        QTimer::singleShot(0, this, [this, themes, count]() { importThemes(themes, count); });
    };
    connect(_tools, &KameTools::themeExtracted, this, [next](bool success, const QString &) { next(success); });
    _tools->extractTheme(theme, output + "/theme.rc", output);
    // Without kame-tools no signal ever arrives.
    if (QStandardPaths::findExecutable("kame-tools").isEmpty()) {
        _tools->disconnect(this);
        next(false);
    }
}

void LibraryPage::listen(int slot, QPushButton *button) {
    // The same button stops what it started.
    const bool stop = _playing == button;
    stopListening();
    if (stop) {
        return;
    }
    QString path = selected();
    int category = _category->currentIndex();
    if (category == SOUND_SET) {
        QFile file(path);
        if (!file.open(QIODevice::ReadOnly)) {
            return;
        }
        const QList<QByteArray> sounds = Packs::splitSounds(file.readAll());
        path = root() + "/preview.bcwav";
        QFile out(path);
        if (sounds.value(slot).isEmpty() || !out.open(QIODevice::WriteOnly) || out.write(sounds[slot]) < 0) {
            return;
        }
    }
    _player->unload();
    _player->loadFile(path);
    _player->setLooping(false);
    _player->play();
    if (_player->isPlaying()) {
        _playing = button;
        button->setText(tr("Stop"));
        _playback->start();
    }
}

void LibraryPage::stopListening() {
    _playback->stop();
    _player->unload();
    if (_playing != nullptr) {
        _playing->setText(tr("Listen"));
        _playing = nullptr;
    }
}

// Every place the chosen entry can go to has its own button, so nothing has to be picked first.
void LibraryPage::showActions() {
    stopListening();
    // The old buttons go at once, so only the current ones can be found and clicked.
    QLayoutItem *old;
    while ((old = _actions->layout()->takeAt(0)) != nullptr) {
        if (old->widget() != nullptr) {
            old->widget()->hide();
            old->widget()->setParent(nullptr);
            old->widget()->deleteLater();
        }
        delete old;
    }
    const QString path = selected();
    if (path.isEmpty()) {
        return;
    }
    const int category = _category->currentIndex();
    QWidget *panel = new QWidget();
    QGridLayout *grid = new QGridLayout(panel);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(8);
    auto use = [this](const QString &text, int target) {
        QPushButton *button = new QPushButton(text);
        button->setObjectName("use");
        connect(button, &QPushButton::clicked, this, [this, target]() { apply(target); });
        return button;
    };
    auto play = [this](int slot) {
        QPushButton *button = new QPushButton(tr("Listen"));
        button->setMinimumWidth(100);
        connect(button, &QPushButton::clicked, this, [this, slot, button]() { listen(slot, button); });
        return button;
    };
    const QStringList slotTitles = {tr("Cursor"), tr("Launch"), tr("Folder"), tr("Close"),
        tr("Frame 0"), tr("Frame 1"), tr("Frame 2"), tr("Open Lid")};
    switch (category) {
        case WALLPAPER_TOP_OR_BOTTOM:
            grid->addWidget(use(tr("Use on Top Screen"), 0), 0, 0);
            grid->addWidget(use(tr("Use on Bottom Screen"), 1), 0, 1);
            break;
        case FOLDER:
            if (filesOf(_list->currentItem()).size() == 2) {
                grid->addWidget(use(tr("Use in Theme"), 0), 0, 0);
            } else {
                grid->addWidget(use(tr("Use as Closed Folder"), 0), 0, 0);
                grid->addWidget(use(tr("Use as Open Folder"), 1), 0, 1);
            }
            break;
        case MUSIC:
            grid->addWidget(play(0), 0, 0);
            grid->addWidget(use(tr("Use in Theme"), 0), 0, 1);
            break;
        case SOUND: {
            grid->addWidget(play(0), 0, 0);
            grid->addWidget(new QLabel(tr("Use this sound for:")), 1, 0, 1, 4);
            for (int i = 0; i < slotTitles.size(); i++) {
                grid->addWidget(use(slotTitles[i], i), 2 + i / 4, i % 4);
            }
            break;
        }
        case SOUND_SET: {
            QFile file(path);
            const QList<QByteArray> sounds = file.open(QIODevice::ReadOnly) ? Packs::splitSounds(file.readAll()) : QList<QByteArray>();
            int row = 0;
            for (int i = 0; i < sounds.size() && i < slotTitles.size(); i++) {
                if (sounds[i].isEmpty()) {
                    continue;
                }
                grid->addWidget(new QLabel(slotTitles[i]), row, 0);
                grid->addWidget(play(i), row, 1);
                grid->addWidget(use(tr("Use"), i + 1), row, 2);
                row++;
            }
            grid->addWidget(use(tr("Use All Sounds"), 0), row, 0, 1, 3);
            break;
        }
        default:
            grid->addWidget(use(tr("Use in Theme"), 0), 0, 0);
            break;
    }
    // Keep the buttons together on the left instead of stretching them across the window.
    grid->setColumnStretch(4, 1);
    _actions->layout()->addWidget(panel);
}

void LibraryPage::hideEvent(QHideEvent *event) {
    stopListening();
    QWidget::hideEvent(event);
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
        QFile installed(packFolder() + "/digest");
        if (installed.open(QIODevice::ReadOnly) && QString::fromLatin1(installed.readAll()) == digest) {
            finish(tr("The resource pack is already up to date."));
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
                // Unpacking checks every picture and sound, which takes a while: it runs on a worker
                // thread so the window stays responsive. It cannot be cancelled half way.
                progress->setLabelText(tr("Unpacking..."));
                progress->setCancelButton(nullptr);
                progress->setRange(0, 0);
                // Unpack beside the old pack first, so a failure never destroys a working one.
                const QString staging = packFolder() + ".new";
                auto error = std::make_shared<QString>();
                auto added = std::make_shared<int>(-1);
                QThread *worker = QThread::create([path, staging, error, added]() {
                    QDir(staging).removeRecursively();
                    *added = Packs::install(path, staging, error.get());
                });
                connect(worker, &QThread::finished, worker, &QObject::deleteLater);
                connect(worker, &QThread::finished, progress, [path, staging, error, added, digest, finish]() {
                    QString message;
                    if (*added < 0) {
                        message = *error;
                    } else {
                        // Move the old pack aside, put the new one in its place and bring the old one
                        // back if that fails (a locked file on Windows, for example).
                        const QString pack = packFolder();
                        const QString old = pack + ".old";
                        QDir(old).removeRecursively();
                        const bool hadPack = QFileInfo::exists(pack);
                        bool replaced = false;
                        if (!hadPack || QDir().rename(pack, old)) {
                            replaced = QDir().rename(staging, pack);
                            if (!replaced && hadPack) {
                                QDir().rename(old, pack);
                            }
                        }
                        if (replaced) {
                            QDir(old).removeRecursively();
                            QFile marker(pack + "/digest");
                            if (marker.open(QIODevice::WriteOnly)) {
                                marker.write(digest.toLatin1());
                            }
                            message = tr("Installed %n item(s).", "", *added);
                        } else {
                            // Same text as Packs::install, so the existing translations apply.
                            message = QObject::tr("The pack could not be written to disk.");
                        }
                    }
                    QDir(staging).removeRecursively();
                    QFile::remove(path);
                    finish(message);
                });
                worker->start();
                return;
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
        static const QMap<int, int> kinds = {{FOLDER, Packs::FOLDER_TEXTURE}, {FILE_ICON, Packs::ICON_TEXTURE},
            {MUSIC, Packs::MUSIC}, {SOUND_SET, Packs::SOUND_SET}};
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
            if (category == FILE_ICON && item.files.size() < 2) {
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

void LibraryPage::apply(int target) {
    QString path = selected();
    if (path.isEmpty()) {
        return;
    }
    int category = _category->currentIndex();
    if (category < MUSIC && (_hue->value() != 0 || _saturation->value() != 100 || _brightness->value() != 100)) {
        QDir dir(root() + "/recolored");
        dir.mkpath(".");
        QString copy = dir.filePath(QString("%1_h%5_%2_%3_%4.png").arg(QFileInfo(path).completeBaseName())
            .arg(_hue->value()).arg(_saturation->value()).arg(_brightness->value()).arg(_targetHue));
        if (!recolor(QImage(path), _hue->value(), _saturation->value(), _brightness->value(), _targetHue).save(copy, "PNG")) {
            QMessageBox::warning(_window, tr("File Write Error"), tr("The recolored texture could not be saved."));
            return;
        }
        path = copy;
    }
    const QString slot = Packs::slotNames().value(target);
    QStringList files = filesOf(_list->currentItem());
    files[0] = path;
    // A folder or icon pair recolors both images and applies both.
    if ((category == FOLDER || category == FILE_ICON) && files.size() == 2 && path != selected()) {
        QString open = path + ".open.png";
        recolor(QImage(files[1]), _hue->value(), _saturation->value(), _brightness->value(), _targetHue).save(open, "PNG");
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
            case FILE_ICON:
                if (files.size() == 2) {
                    SourceFile::fileicons = files;
                } else {
                    // A single icon goes where its size fits.
                    SourceFile::fileicons[size == SMALL_ICON_SIZE ? 1 : 0] = path;
                }
                break;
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

void LibraryPage::applyVariation(const QColor &color) {
    int from = _targetHue >= 0 ? _targetHue : mainHue(QImage(selected()));
    if (from < 0) {
        _window->statusBar()->showMessage(tr("This picture has no strong color to change."), 5000);
        return;
    }
    int shift = (color.hsvHue() - from + 540) % 360 - 180;
    _hue->setValue(shift);
}

// Clicking the preview picks the color the hue controls act on.
bool LibraryPage::eventFilter(QObject *object, QEvent *event) {
    if (object == _preview && event->type() == QEvent::MouseButtonPress && !selected().isEmpty()) {
        QColor color = _preview->grab().toImage().pixelColor(static_cast<QMouseEvent*>(event)->position().toPoint() * _preview->devicePixelRatioF());
        _targetHue = color.hsvSaturation() > 40 ? color.hsvHue() : -1;
        _window->statusBar()->showMessage(_targetHue < 0 ? tr("The hue controls change all colors.") : tr("The hue controls now change only that color."), 5000);
        updatePreview();
        return true;
    }
    return QWidget::eventFilter(object, event);
}

void LibraryPage::freeUpSpace() {
    QMessageBox box(QMessageBox::Question, tr("Free Up Space"),
        tr("Delete your imports, or everything including the resource pack? Themes that use deleted files will report them as missing."),
        QMessageBox::Cancel, _window);
    QPushButton *mine = box.addButton(tr("My Imports"), QMessageBox::DestructiveRole);
    QPushButton *everything = box.addButton(tr("Everything"), QMessageBox::DestructiveRole);
    box.exec();
    if (box.clickedButton() == everything) {
        QDir(root()).removeRecursively();
    } else if (box.clickedButton() == mine) {
        for (const char *folder : FOLDERS) {
            QDir(root() + "/" + folder).removeRecursively();
        }
        for (const char *folder : {SMALL_ICONS, "imported", "recolored", "sets", "themezer"}) {
            QDir(root() + "/" + folder).removeRecursively();
        }
    }
    refresh();
}
