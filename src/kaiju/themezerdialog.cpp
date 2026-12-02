// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QDesktopServices>

#include "themezerdialog.h"
#include "../dock/settingswidget.h"
#include "librarypage.h"
#include "credits.h"
#include "audio.h"
#include "sendtoconsole.h"
#include "packs.h"
#include "../kamewidget.h"
#include "../kametools.h"
#include "../sourcefile.h"
#include "../miniz.h"
#include "../preview/adpcmplayer.h"
#include "qrcode.h"

static QByteArray readFile(const QString &path) {
    QFile file(path);
    return file.open(QIODevice::ReadOnly) ? file.readAll() : QByteArray();
}

static bool writeFile(const QString &path, const QByteArray &data) {
    QFile file(path);
    return file.open(QIODevice::WriteOnly) && file.write(data) == data.size();
}

// A file from a theme archive, found by name in any folder and any letter case.
static QByteArray fromArchive(const QString &archive, const QString &name) {
    QByteArray input = readFile(archive);
    mz_zip_archive zip = {};
    if (!mz_zip_reader_init_mem(&zip, input.constData(), input.size(), 0)) {
        return QByteArray();
    }
    QByteArray result;
    for (mz_uint i = 0; i < mz_zip_reader_get_num_files(&zip); i++) {
        mz_zip_archive_file_stat stat;
        if (mz_zip_reader_file_stat(&zip, i, &stat) && stat.m_uncomp_size < 16 * 1024 * 1024
                && QFileInfo(QString::fromUtf8(stat.m_filename)).fileName().compare(name, Qt::CaseInsensitive) == 0) {
            result = QByteArray(static_cast<qsizetype>(stat.m_uncomp_size), 0);
            if (!mz_zip_reader_extract_to_mem(&zip, i, result.data(), result.size(), 0)) {
                result.clear();
            }
            break;
        }
    }
    mz_zip_reader_end(&zip);
    return result;
}

// The sound files kame-tools unpacks, in slot order.
static const QStringList &soundFiles() {
    static const QStringList names = {"cursor.bcwav", "launch.bcwav", "folder.bcwav", "close.bcwav", "frame0.bcwav", "frame1.bcwav",
                                      "frame2.bcwav", "openlid.bcwav"};
    return names;
}

static QString themeName() {
    return SourceFile::shorttitle[2].isEmpty() ? SourceFile::shorttitle[0] : SourceFile::shorttitle[2];
}

ThemezerDialog::ThemezerDialog(KameWidget *window, Tab tab, Themezer::Search kind)
        : QDialog(window), _window(window), _themezer(Themezer::shared()), _waiting(false) {
    setWindowTitle(tr("Themezer"));
    resize(820, 620);
    _player = new AdpcmPlayer(this);
    // Sounds are decoded in the background, so problems are reported when they happen.
    connect(_player, &AdpcmPlayer::streamError, this, [this]() { _status->setText(_player->errors().toHtmlEscaped()); });
    connect(_player, &AdpcmPlayer::fileError, this, [this]() { _status->setText(_player->description().toHtmlEscaped()); });
    _player->hide();
    _playback = new QTimer(this);
    _playback->setInterval(150);
    connect(_playback, &QTimer::timeout, this, [this]() {
        if (_started && !_player->isPlaying()) {
            stopListening();
        }
    });
    _tools = new KameTools(this);

    _account = new QLabel();
    _signIn = new QPushButton();
    connect(_signIn, &QPushButton::clicked, this, &ThemezerDialog::signInOrOut);
    QHBoxLayout *account = new QHBoxLayout();
    account->addWidget(_account, 1);
    account->addWidget(_signIn);

    _tabs = new QTabWidget();
    _tabs->addTab(createSearch(kind), tr("Search"));
    _tabs->addTab(createUpload(), tr("Upload"));
    _tabs->addTab(createInstall(), tr("Install on 3DS"));
    _tabs->setCurrentIndex(tab);

    _status = new QLabel();
    _status->setWordWrap(true);
    _status->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    _status->setTextInteractionFlags(Qt::TextBrowserInteraction);
    _status->setOpenExternalLinks(true);

    QDialogButtonBox *close = new QDialogButtonBox(QDialogButtonBox::Close);
    connect(close, &QDialogButtonBox::rejected, this, &QDialog::reject);
    connect(this, &QDialog::finished, this, [this]() {
        if (_waiting) {
            _themezer->cancelSignIn();
        }
        stopListening();
    });

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(account);
    layout->addWidget(_tabs, 1);
    layout->addWidget(_status);
    layout->addWidget(close);

    // Enter in a text field must not press a button: every QPushButton in a dialog is
    // auto-default, so Enter in the search box also clicked Sign In / Log Out.
    // The search box searches on Enter by itself.
    for (QPushButton *button : findChildren<QPushButton *>()) {
        button->setAutoDefault(false);
        button->setDefault(false);
    }

    connect(window->consolewidget()->consoleMenu(), &ConsoleMenu::archiveBuilt, this, &ThemezerDialog::built);

    updateAccount();
    QPointer<ThemezerDialog> self(this);
    _themezer->restore([self](const QString &error) {
        if (self) {
            self->updateAccount(error);
        }
    });
}

QWidget *ThemezerDialog::createSearch(Themezer::Search kind) {
    _query = new QLineEdit();
    _query->setPlaceholderText(tr("Search Themezer..."));
    _kind = new QComboBox();
    _kind->addItems(QStringList() << tr("Themes") << tr("Music") << tr("Folder textures") << tr("File icons") << tr("Sound effects"));
    _kind->setCurrentIndex(kind);
    // The list always shows what the dropdown says.
    connect(_kind, &QComboBox::currentIndexChanged, this, [this]() {
        if (_search > 0 || !_query->text().isEmpty()) {
            search();
        }
    });
    QPushButton *find = new QPushButton(tr("Search"));
    connect(find, &QPushButton::clicked, this, &ThemezerDialog::search);
    connect(_query, &QLineEdit::returnPressed, this, &ThemezerDialog::search);
    _results = new QListWidget();
    connect(_results, &QListWidget::currentRowChanged, this, &ThemezerDialog::updateButtons);
    connect(_results, &QListWidget::currentRowChanged, this, &ThemezerDialog::showPictures);
    _pictureColumn = new QWidget();
    _pictureColumn->setFixedWidth(260);
    QVBoxLayout *pictures = new QVBoxLayout(_pictureColumn);
    pictures->setContentsMargins(0, 0, 0, 0);
    for (QLabel *&picture : _pictures) {
        picture = new QLabel();
        picture->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
        pictures->addWidget(picture);
    }
    pictures->addStretch();
    _pictureColumn->setVisible(kind != Themezer::MUSIC && kind != Themezer::SOUNDS);
    _soundColumn = new QWidget();
    _soundColumn->setFixedWidth(260);
    QVBoxLayout *sounds = new QVBoxLayout(_soundColumn);
    sounds->setContentsMargins(0, 0, 0, 0);
    sounds->addWidget(new QLabel(tr("Listen to the theme's sounds:")));
    const QStringList slotTitles = {tr("Cursor"), tr("Launch"), tr("Folder"), tr("Close"),
        tr("Frame 0"), tr("Frame 1"), tr("Frame 2"), tr("Open Lid")};
    for (int i = 0; i < 8; i++) {
        _sounds[i] = new QPushButton(slotTitles[i]);
        _sounds[i]->setProperty("title", slotTitles[i]);
        _sounds[i]->setEnabled(false);
        connect(_sounds[i], &QPushButton::clicked, this, [this, i]() { playSound(i); });
        sounds->addWidget(_sounds[i]);
    }
    sounds->addStretch();
    _soundColumn->setVisible(kind == Themezer::SOUNDS);
    _open = new QPushButton(tr("Open Theme"));
    _add = new QPushButton(tr("Add to Library"));
    _apply = new QPushButton(tr("Apply to Theme"));
    connect(_apply, &QPushButton::clicked, this, &ThemezerDialog::applySelected);
    _listen = new QPushButton(tr("Listen"));
    _page = new QPushButton(tr("View Page"));
    connect(_open, &QPushButton::clicked, this, [this]() { downloadSelected(false); });
    connect(_add, &QPushButton::clicked, this, [this]() { downloadSelected(true); });
    connect(_listen, &QPushButton::clicked, this, [this]() { _listening ? stopListening() : listen(); });
    connect(_results, &QListWidget::currentRowChanged, this, &ThemezerDialog::stopListening);
    connect(_results, &QListWidget::currentRowChanged, this, &ThemezerDialog::loadSounds);
    connect(_page, &QPushButton::clicked, this, [this]() {
        QUrl url(_themes.value(_results->currentRow()).pageUrl);
        if (url.scheme() == "https") {
            QDesktopServices::openUrl(url);
        }
    });

    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    QHBoxLayout *top = new QHBoxLayout();
    top->addWidget(_query, 1);
    top->addWidget(_kind);
    top->addWidget(find);
    QHBoxLayout *bottom = new QHBoxLayout();
    bottom->addWidget(_listen);
    bottom->addWidget(_page);
    bottom->addStretch();
    bottom->addWidget(_apply);
    bottom->addWidget(_add);
    bottom->addWidget(_open);
    layout->addLayout(top);
    QHBoxLayout *middle = new QHBoxLayout();
    middle->addWidget(_results, 1);
    middle->addWidget(_pictureColumn);
    middle->addWidget(_soundColumn);
    layout->addLayout(middle, 1);
    layout->addLayout(bottom);
    updateButtons();
    return page;
}

QWidget *ThemezerDialog::createUpload() {
    QWidget *page = new QWidget();
    QFormLayout *form = new QFormLayout(page);
    // macOS would otherwise leave the fields too narrow for their hints.
    form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    _name = new QLineEdit(themeName().left(32));
    _name->setMaxLength(32);
    _description = new QPlainTextEdit();
    _description->setMaximumHeight(110);
    _tags = new QLineEdit();
    _tags->setPlaceholderText(tr("separated by commas"));
    _bgmInfo = new QLineEdit();
    if (QFileInfo(SourceFile::bgm).isFile()) {
        QString known = Credits::title(SourceFile::bgm);
        _bgmInfo->setText(known.isEmpty() ? Audio::title(SourceFile::bgm) : known);
    }
    _bgmInfo->setPlaceholderText(tr("Artist - title of the music"));
    _private = new QCheckBox(tr("Private (only you can see it)"));
    _private->setChecked(true);
    _nsfw = new QCheckBox(tr("Not safe for work"));
    _ai = new QCheckBox(tr("Contains AI generated images"));
    _upload = new QPushButton(tr("Upload"));
    connect(_upload, &QPushButton::clicked, this, &ThemezerDialog::upload);
    form->addRow(tr("Name"), _name);
    form->addRow(tr("Description"), _description);
    form->addRow(tr("Tags"), _tags);
    form->addRow(tr("Music info"), _bgmInfo);
    form->addRow(_private);
    form->addRow(_nsfw);
    form->addRow(_ai);
    form->addRow(_upload);
    return page;
}

QWidget *ThemezerDialog::createInstall() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    QLabel *hint = new QLabel(tr("Puts the open theme on Themezer for a short while, without publishing it, and shows a QR code "
                                 "to scan with Anemone3DS."));
    hint->setWordWrap(true);
    _code = new QLabel();
    _code->setAlignment(Qt::AlignCenter);
    _code->setMinimumHeight(300);
    _link = new QLineEdit();
    _link->setReadOnly(true);
    _link->hide();
    _install = new QPushButton(tr("Upload and Show QR Code"));
    connect(_install, &QPushButton::clicked, this, &ThemezerDialog::install);
    layout->addWidget(hint);
    layout->addWidget(_code, 1);
    layout->addWidget(_link);
    layout->addWidget(_install);
    return page;
}

void ThemezerDialog::updateAccount(const QString &error) {
    _account->setText(_themezer->signedIn() ? tr("Signed in as %1").arg(_themezer->username()) : tr("Not signed in"));
    _signIn->setText(_waiting ? tr("Cancel Sign In") : _themezer->signedIn() ? tr("Log Out") : tr("Sign In..."));
    _upload->setEnabled(_themezer->signedIn());
    _upload->setToolTip(_themezer->signedIn() ? QString() : tr("Sign in first."));
    if (!error.isEmpty()) {
        _status->setText(error.toHtmlEscaped());
    }
}

void ThemezerDialog::signInOrOut() {
    if (_waiting) {
        _waiting = false;
        _themezer->cancelSignIn();
        _status->clear();
    } else if (_themezer->signedIn()) {
        _themezer->signOut();
    } else {
        QPointer<ThemezerDialog> self(this);
        _waiting = true;
        QUrl url = _themezer->startSignIn([self](const QString &error) {
            if (self) {
                self->_waiting = false;
                self->_status->clear();
                self->updateAccount(error);
            }
        });
        if (url.isValid()) {
            // Themezer's own page handles the password; this app never sees it.
            QDesktopServices::openUrl(url);
            _status->setText(tr("Sign in and allow access in your browser. The permission page names Umami 3DS Theme Editor, "
                                "whose app registration Kaiju uses."));
        }
    }
    updateAccount();
}

void ThemezerDialog::search() {
    _status->setText(tr("Searching..."));
    QPointer<ThemezerDialog> self(this);
    const Themezer::Search kind = static_cast<Themezer::Search>(_kind->currentIndex());
    const int number = ++_search;
    // The old results are for another search, so they go right away.
    _shownKind = kind;
    stopListening();
    _themes.clear();
    _results->clear();
    // Music and sound effects have no pictures.
    _pictureColumn->setVisible(kind != Themezer::MUSIC && kind != Themezer::SOUNDS);
    _soundColumn->setVisible(kind == Themezer::SOUNDS);
    loadSounds();
    updateButtons();
    _themezer->search(_query->text(), kind, [self, kind, number](const QList<Themezer::Theme> &themes, const QString &error) {
        if (!self || self->_search != number) {
            return;
        }
        self->_themes = themes;
        self->_results->clear();
        for (const Themezer::Theme &theme : themes) {
            QString text = theme.creator.isEmpty() ? theme.name : tr("%1 by %2").arg(theme.name, theme.creator);
            if (kind == Themezer::MUSIC && !theme.bgmInfo.isEmpty()) {
                text = theme.bgmInfo + "  (" + text + ")";
            }
            self->_results->addItem(text);
        }
        self->_status->setText(!error.isEmpty() ? error.toHtmlEscaped() : themes.isEmpty() ? tr("Nothing found.") : QString());
        self->updateButtons();
    });
}

void ThemezerDialog::updateButtons() {
    int row = _results->currentRow();
    bool chosen = row >= 0 && row < _themes.size();
    _open->setEnabled(chosen);
    _add->setEnabled(chosen);
    _page->setEnabled(chosen);
    // A whole theme is opened instead.
    _apply->setVisible(_shownKind != Themezer::ALL);
    _apply->setEnabled(chosen);
    // Only a music search is about the music; elsewhere a Listen button would be misleading.
    _listen->setVisible(_shownKind == Themezer::MUSIC);
    _listen->setEnabled(chosen && !_themes[row].bgmPreviewUrl.isEmpty());
}

void ThemezerDialog::showPictures() {
    for (QLabel *picture : _pictures) {
        picture->clear();
    }
    const QStringList urls = _themes.value(_results->currentRow()).imageUrls;
    for (int i = 0; i < urls.size() && i < 2; i++) {
        const QString address = urls[i];
        const QUrl url(address);
        if (url.scheme() != "https") {
            continue;
        }
        if (_cache.contains(address)) {
            _pictures[i]->setPixmap(_cache.value(address));
            continue;
        }
        _pictures[i]->setText(tr("Loading preview..."));
        QPointer<ThemezerDialog> self(this);
        const Themezer::Search kind = _shownKind;
        _themezer->download(url, [self, address, kind, i](const QByteArray &data, const QString &) {
            if (!self) {
                return;
            }
            QPixmap picture;
            if (picture.loadFromData(data)) {
                // Icons are small, so they are shown enlarged with sharp pixels.
                const bool small = picture.width() <= 128 && picture.height() <= 128;
                picture = small ? picture.scaled(picture.size() * (kind == Themezer::ICONS ? 1 : 2), Qt::KeepAspectRatio, Qt::FastTransformation)
                                : picture.scaledToWidth(qMin(picture.width(), 256), Qt::SmoothTransformation);
                self->_cache.insert(address, picture);
            }
            // Another result may have been picked meanwhile.
            const int index = self->_themes.value(self->_results->currentRow()).imageUrls.indexOf(address);
            if (index == i) {
                if (picture.isNull()) {
                    self->_pictures[i]->clear();
                } else {
                    self->_pictures[i]->setPixmap(picture);
                }
            }
        });
    }
}

void ThemezerDialog::downloadSelected(bool toLibrary) {
    Themezer::Theme theme = _themes.value(_results->currentRow());
    if (theme.hexId.isEmpty()) {
        return;
    }
    busy(true);
    _status->setText(tr("Downloading..."));
    QPointer<ThemezerDialog> self(this);
    _themezer->download(_themezer->themeDownloadUrl(theme.hexId), [self, theme, toLibrary](const QByteArray &data, const QString &error) {
        if (!self) {
            return;
        }
        self->busy(false);
        QString folder = SettingsWidget::tempFolder() + "/themezer";
        QDir().mkpath(folder);
        QString id = theme.hexId;
        id.remove(QRegularExpression("[^A-Za-z0-9]"));
        QString archive = folder + "/themezer-T" + id + ".zip";
        if (!data.startsWith("PK") || !writeFile(archive, data)) {
            self->_status->setText(tr("The theme could not be downloaded. %1").arg(error.toHtmlEscaped()));
            return;
        }
        if (!toLibrary) {
            Credits::remember("themezer-T" + id, theme.name, theme.creator, theme.pageUrl);
            KameWidget *window = self->_window;
            self->accept();
            QTimer::singleShot(0, window, [window, archive]() { window->openAny(archive); });
            return;
        }
        QString output = folder + "/library-T" + id;
        QDir(output).removeRecursively();
        QDir().mkpath(output);
        const QString creditName = theme.name, creator = theme.creator, page = theme.pageUrl;
        self->busy(true);
        self->_status->setText(tr("Unpacking..."));
        connect(self->_tools, &KameTools::themeExtracted, self, [self, output, creditName, creator, page](bool success, const QString &) {
            self->_tools->disconnect(self);
            self->busy(false);
            int added = 0;
            QDirIterator it(output, QDir::Files, QDirIterator::Subdirectories);
            while (success && it.hasNext()) {
                QString stored;
                if (LibraryPage::store(it.next(), &stored)) {
                    Credits::remember(stored, creditName, creator, page);
                    added++;
                }
            }
            self->_status->setText(success ? tr("Added %n item(s) to the library.", "", added)
                                           : tr("The theme could not be unpacked. Check that kame-tools is installed."));
        });
        self->_tools->extractTheme(archive, output + "/theme.rc", output);
    });
}

void ThemezerDialog::applySelected() {
    const Themezer::Theme theme = _themes.value(_results->currentRow());
    const Themezer::Search kind = _shownKind;
    if (theme.hexId.isEmpty() || kind == Themezer::ALL) {
        return;
    }
    stopListening();
    busy(true);
    _status->setText(tr("Downloading..."));
    QPointer<ThemezerDialog> self(this);
    _themezer->download(_themezer->themeDownloadUrl(theme.hexId), [self, theme, kind](const QByteArray &data, const QString &error) {
        if (!self) {
            return;
        }
        self->busy(false);
        // Closing the window cancels.
        if (!self->isVisible()) {
            return;
        }
        const QString archive = self->_temp.filePath("apply.zip");
        if (!data.startsWith("PK") || !writeFile(archive, data)) {
            self->_status->setText(tr("The theme could not be downloaded. %1").arg(error.toHtmlEscaped()));
            return;
        }
        const QString unpacked = self->_temp.filePath("apply");
        QDir(unpacked).removeRecursively();
        QDir().mkpath(unpacked);
        // The music is a file of its own in the archive, so it needs no unpacking.
        if (kind == Themezer::MUSIC) {
            const QByteArray music = fromArchive(archive, "bgm.bcstm");
            if (!music.isEmpty()) {
                writeFile(unpacked + "/bgm.bcstm", music);
            }
            self->applyFiles(theme, kind, unpacked);
            return;
        }
        self->busy(true);
        self->_status->setText(tr("Unpacking..."));
        connect(self->_tools, &KameTools::themeExtracted, self, [self, theme, kind, unpacked](bool success, const QString &) {
            self->_tools->disconnect(self);
            self->busy(false);
            if (!self->isVisible()) {
                return;
            }
            if (!success) {
                self->_status->setText(tr("The theme could not be unpacked. Check that kame-tools is installed."));
                return;
            }
            self->applyFiles(theme, kind, unpacked);
        });
        self->_tools->extractTheme(archive, unpacked + "/theme.rc", unpacked);
    });
}

void ThemezerDialog::applyFiles(const Themezer::Theme &theme, Themezer::Search kind, const QString &unpacked) {
    // The names kame-tools gives the parts, in the order of the places they go to.
    QStringList names;
    switch (kind) {
        case Themezer::MUSIC: names = {"bgm.bcstm"}; break;
        case Themezer::FOLDERS: names = {"defaultfolder.png", "openedfolder.png"}; break;
        case Themezer::ICONS: names = {"largefile.png", "smallfile.png"}; break;
        case Themezer::SOUNDS: names = soundFiles(); break;
        default: return;
    }
    // The theme keeps pointing at these files, so they are stored with the library.
    QString id = theme.hexId;
    id.remove(QRegularExpression("[^A-Za-z0-9]"));
    const QString folder = LibraryPage::root() + "/themezer/T" + id;
    QDir().mkpath(folder);
    QStringList files;
    int found = 0;
    for (const QString &name : names) {
        const QByteArray data = readFile(unpacked + "/" + name);
        QString path = data.isEmpty() ? QString() : folder + "/" + name;
        if (!path.isEmpty() && !writeFile(path, data)) {
            _status->setText(tr("The theme could not be downloaded. %1").arg(QString()));
            return;
        }
        if (!path.isEmpty()) {
            Credits::remember(path, theme.name, theme.creator, theme.pageUrl);
            found++;
        }
        files << path;
    }
    if (found == 0) {
        _status->setText(tr("This theme has nothing of that kind to apply."));
        return;
    }
    // Places the theme has no file for keep what they had.
    _window->applyEdit([&files, &theme, kind]() {
        if (kind == Themezer::MUSIC) {
            SourceFile::bgm = files[0];
            if (!theme.bgmInfo.isEmpty()) {
                Credits::rememberTitle(files[0], theme.bgmInfo);
            }
        } else if (kind == Themezer::SOUNDS) {
            const QStringList slotNames = Packs::slotNames();
            for (int i = 0; i < files.size(); i++) {
                if (!files[i].isEmpty()) {
                    SourceFile::sfxes[slotNames[i]] = files[i];
                }
            }
        } else {
            QStringList &icons = kind == Themezer::FOLDERS ? SourceFile::foldericons : SourceFile::fileicons;
            for (int i = 0; i < files.size() && i < icons.size(); i++) {
                if (!files[i].isEmpty()) {
                    icons[i] = files[i];
                }
            }
        }
    });
    _status->setText(tr("Applied to the theme. Use Undo to revert."));
}

// Plays the music file of the theme itself, which sounds as it will on the console. Themezer's
// converted preview can sound distorted, so it only stands in when the theme cannot be read.
void ThemezerDialog::listen() {
    const Themezer::Theme theme = _themes.value(_results->currentRow());
    if (theme.hexId.isEmpty()) {
        return;
    }
    _status->setText(tr("Loading preview..."));
    _player->unload();
    _listening = true;
    _listen->setText(tr("Stop"));
    const int request = ++_request;
    QPointer<ThemezerDialog> self(this);
    _themezer->download(_themezer->themeDownloadUrl(theme.hexId), [self, theme, request](const QByteArray &data, const QString &) {
        // Stopped, or another result was picked meanwhile.
        if (!self || self->_request != request) {
            return;
        }
        const QString archive = self->_temp.filePath("listen.zip");
        const QByteArray music = data.startsWith("PK") && writeFile(archive, data) ? fromArchive(archive, "bgm.bcstm") : QByteArray();
        const QString path = self->_temp.filePath("listen.bcstm");
        if (!music.isEmpty() && writeFile(path, music)) {
            self->play(path);
        } else {
            self->listenToPreview(theme);
        }
    });
}

void ThemezerDialog::play(const QString &path) {
    _player->unload();
    _player->loadFile(path);
    _player->setLooping(false);
    _player->play();
    const QString error = _player->errors();
    if (_player->isPlaying()) {
        _started = true;
        _playback->start();
    } else {
        stopListening();
    }
    _status->setText(error.toHtmlEscaped());
}

void ThemezerDialog::stopListening() {
    const bool loading = _listening && !_started;
    _request++;
    _listening = false;
    _started = false;
    _playback->stop();
    _player->unload();
    _listen->setText(tr("Listen"));
    if (_playingSlot >= 0) {
        _sounds[_playingSlot]->setText(_sounds[_playingSlot]->property("title").toString());
        _playingSlot = -1;
    }
    if (loading) {
        _status->clear();
    }
}

void ThemezerDialog::listenToPreview(const Themezer::Theme &theme) {
    QUrl url(theme.bgmPreviewUrl);
    if (url.scheme() != "https") {
        stopListening();
        _status->setText(tr("The preview could not be loaded. %1").arg(QString()));
        return;
    }
    const int request = _request;
    QPointer<ThemezerDialog> self(this);
    _themezer->download(url, [self, url, request](const QByteArray &data, const QString &error) {
        if (!self || self->_request != request) {
            return;
        }
        QString suffix = QFileInfo(url.path()).suffix().toLower();
        if (data.startsWith("OggS")) {
            suffix = "ogg";
        } else if (data.startsWith("RIFF")) {
            suffix = "wav";
        } else if (suffix.isEmpty() || suffix.size() > 5) {
            suffix = "mp3";
        }
        QString path = self->_temp.filePath("preview." + suffix);
        if (data.isEmpty() || !writeFile(path, data)) {
            self->stopListening();
            self->_status->setText(tr("The preview could not be loaded. %1").arg(error.toHtmlEscaped()));
            return;
        }
        self->play(path);
    });
}

// The sounds sit inside the theme's body, so the theme is downloaded and unpacked by kame-tools.
void ThemezerDialog::loadSounds() {
    const int request = ++_soundRequest;
    for (QPushButton *button : _sounds) {
        button->setEnabled(false);
    }
    const Themezer::Theme theme = _themes.value(_results->currentRow());
    if (_shownKind != Themezer::SOUNDS || theme.hexId.isEmpty()) {
        return;
    }
    if (_soundFolders.contains(theme.hexId)) {
        showSounds(_soundFolders.value(theme.hexId));
        return;
    }
    _status->setText(tr("Loading sounds..."));
    const QString hexId = theme.hexId;
    QString id = hexId;
    id.remove(QRegularExpression("[^A-Za-z0-9]"));
    QPointer<ThemezerDialog> self(this);
    _themezer->download(_themezer->themeDownloadUrl(hexId), [self, request, hexId, id](const QByteArray &data, const QString &error) {
        // Another result was picked meanwhile.
        if (!self || self->_soundRequest != request) {
            return;
        }
        const QString archive = self->_temp.filePath("sounds-" + id + ".zip");
        if (!data.startsWith("PK") || !writeFile(archive, data)) {
            self->_status->setText(tr("The sounds could not be loaded. %1").arg(error.toHtmlEscaped()));
            return;
        }
        const QString folder = self->_temp.filePath("sounds-" + id);
        QDir(folder).removeRecursively();
        QDir().mkpath(folder);
        // Its own kame-tools, so applying or adding to the library at the same time is not mixed up.
        delete self->_soundTools;
        self->_soundTools = new KameTools(self);
        connect(self->_soundTools, &KameTools::themeExtracted, self, [self, request, hexId, folder](bool success, const QString &) {
            if (success) {
                self->_soundFolders.insert(hexId, folder);
            }
            if (self->_soundRequest != request) {
                return;
            }
            if (!success) {
                self->_status->setText(tr("The theme could not be unpacked. Check that kame-tools is installed."));
                return;
            }
            self->_status->clear();
            self->showSounds(folder);
        });
        self->_soundTools->extractTheme(archive, folder + "/theme.rc", folder);
    });
}

void ThemezerDialog::showSounds(const QString &folder) {
    int found = 0;
    for (int i = 0; i < 8; i++) {
        const bool exists = QFileInfo(folder + "/" + soundFiles()[i]).size() > 0;
        _sounds[i]->setEnabled(exists);
        found += exists ? 1 : 0;
    }
    if (found == 0) {
        _status->setText(tr("This theme has no sound effects of its own."));
    }
}

void ThemezerDialog::playSound(int slot) {
    // The same button stops what it started.
    const bool same = _playingSlot == slot;
    stopListening();
    const QString folder = _soundFolders.value(_themes.value(_results->currentRow()).hexId);
    if (same || folder.isEmpty()) {
        return;
    }
    _playingSlot = slot;
    _sounds[slot]->setText(tr("Stop"));
    play(folder + "/" + soundFiles()[slot]);
}

// Builds the open theme as a ZIP with kame-tools, then hands it to done().
void ThemezerDialog::buildTheme(std::function<void(const QString &)> done) {
    busy(true);
    _status->setText(tr("Building theme..."));
    _built = done;
    QFile::remove(_temp.filePath("theme.zip"));
    if (!_window->consolewidget()->consoleMenu()->buildArchive(_temp.filePath("theme.zip"))) {
        built(false);
    }
}

void ThemezerDialog::built(bool success) {
    if (!_built) {
        return;
    }
    auto done = _built;
    _built = nullptr;
    if (!success) {
        busy(false);
        _status->setText(tr("The theme could not be built. Check that kame-tools is installed."));
        return;
    }
    done(_temp.filePath("theme.zip"));
}

void ThemezerDialog::upload() {
    if (_name->text().trimmed().isEmpty()) {
        _status->setText(tr("Give the theme a name."));
        return;
    }
    if (_tags->text().remove(',').remove(';').trimmed().isEmpty()) {
        _status->setText(tr("Add at least one tag."));
        return;
    }
    buildTheme([this](const QString &archive) {
        Themezer::Upload theme;
        theme.name = _name->text().trimmed();
        theme.description = _description->toPlainText();
        QStringList used;
        used << SourceFile::toptexture << SourceFile::bottomtexture << SourceFile::foldericons << SourceFile::fileicons
             << SourceFile::bgm << SourceFile::sfxes.values();
        QString credits = Credits::markdown(used, _themezer->username());
        if (!credits.isEmpty() && !theme.description.contains("**Credits**")) {
            theme.description = (theme.description.trimmed() + "\n\n" + credits).trimmed();
        }
        static const QRegularExpression separators("[,;\\n]");
        for (QString tag : _tags->text().split(separators, Qt::SkipEmptyParts)) {
            tag = tag.trimmed();
            if (!tag.isEmpty() && !theme.tags.contains(tag, Qt::CaseInsensitive)) {
                theme.tags << tag;
            }
        }
        theme.isPrivate = _private->isChecked();
        theme.isNsfw = _nsfw->isChecked();
        theme.hasAiImages = _ai->isChecked();
        theme.body = fromArchive(archive, "body_LZ.bin");
        theme.preview = fromArchive(archive, "preview.png");
        theme.bgm = fromArchive(archive, "bgm.bcstm");
        theme.bgmInfo = _bgmInfo->text().trimmed();
        QImage icon(SourceFile::smdhIconPath);
        if (icon.isNull()) {
            icon = QImage(":/defaults/smdh.rgb565.png");
        }
        QBuffer buffer(&theme.icon);
        buffer.open(QIODevice::WriteOnly);
        icon.save(&buffer, "PNG");
        if (theme.body.isEmpty() || theme.preview.isEmpty()) {
            busy(false);
            _status->setText(tr("The theme could not be built."));
            return;
        }
        _pending = theme;
        _status->setText(tr("Checking your themes..."));
        QPointer<ThemezerDialog> self(this);
        _themezer->findOwn(theme.name, [self](const QStringList &ids, const QString &) {
            if (!self) {
                return;
            }
            QString replace;
            if (!ids.isEmpty()) {
                QMessageBox box(QMessageBox::Question, tr("Theme Already Uploaded"),
                    tr("You already have a theme with this name. Replace it, or upload a second one?"), QMessageBox::Cancel, self);
                QPushButton *update = box.addButton(tr("Replace"), QMessageBox::AcceptRole);
                QPushButton *fresh = box.addButton(tr("Upload New"), QMessageBox::AcceptRole);
                box.exec();
                if (box.clickedButton() == update) {
                    replace = ids.first();
                } else if (box.clickedButton() != fresh) {
                    self->busy(false);
                    self->_status->clear();
                    return;
                }
            }
            self->send(replace);
        });
    });
}

void ThemezerDialog::send(const QString &replaceId) {
    _status->setText(tr("Uploading..."));
    QPointer<ThemezerDialog> self(this);
    _themezer->upload(_pending, replaceId, [self](const QString &page, const QString &error) {
        if (!self) {
            return;
        }
        self->busy(false);
        if (page.isEmpty()) {
            self->_status->setText(tr("Upload failed: %1").arg(error.toHtmlEscaped()));
        } else {
            self->_status->setText(tr("Uploaded: %1").arg("<a href=\"" + page.toHtmlEscaped() + "\">" + page.toHtmlEscaped() + "</a>"));
        }
    });
}

void ThemezerDialog::install() {
    _code->clear();
    _link->hide();
    buildTheme([this](const QString &archive) {
        QByteArray zip = SendToConsole::repackage(archive, "KaijuTheme");
        if (zip.isEmpty()) {
            busy(false);
            _status->setText(tr("The theme could not be built."));
            return;
        }
        _status->setText(tr("Uploading..."));
        QPointer<ThemezerDialog> self(this);
        _themezer->remoteInstall(themeName(), zip, [self](const QString &url, const QString &code, const QString &error) {
            if (!self) {
                return;
            }
            self->busy(false);
            if (url.isEmpty()) {
                self->_status->setText(tr("Upload failed: %1").arg(error.toHtmlEscaped()));
                return;
            }
            self->_code->setPixmap(QPixmap::fromImage(QrCode::image(url.toUtf8(), 5)).scaled(300, 300, Qt::KeepAspectRatio));
            self->_link->setText(url);
            self->_link->show();
            self->_status->setText(code.isEmpty() ? tr("Scan the code with Anemone3DS.")
                                                  : tr("Scan the code with Anemone3DS. Install code: %1").arg(code.toHtmlEscaped()));
        });
    });
}

// One network or build job at a time.
void ThemezerDialog::busy(bool value) {
    _tabs->setEnabled(!value);
    _signIn->setEnabled(!value);
}
