// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <QFontDatabase>
#include <QOffscreenSurface>
#include <QOpenGLFunctions>
#include <QOpenGLContext>
#include <QDesktopServices>

#include "kamewidget.h"
#include "dock/pathlabel.h"
#include "dock/kameaccordion/contentpane.h"
#include "kaiju/previewpanel.h"
#include "sourcefile.h"
#include "color.h"
#include "appearance.h"
#include "preview/preview.h"
#include "dock/kameaccordion/kameaccordion.h"
#include "dock/kameslider.h"
#include "dock/infodialog.h"
#include "kaiju/autocolors.h"
#include "kaiju/colortools.h"
#include "kaiju/librarypage.h"
#include "kaiju/sendtoconsole.h"
#include "kaiju/webthemes.h"
#include "kaiju/themezerdialog.h"
#include "kaiju/updater.h"
#include "kaiju/discordpresence.h"
#include "kaiju/extras.h"

static const int HISTORY_LIMIT = 200;
static const int BGM_LIMIT = 3371008;
static const int SFX_LIMIT = 0x2dc00;

KameWidget::KameWidget(QWidget * parent) : QMainWindow(parent) {
    Q_INIT_RESOURCE(kameeditor);
    QFontDatabase::addApplicationFont(":/resources/fonts/NimbusSans-Regular.otf");

    _consoleWidget = nullptr;
    _updater = nullptr;
    isValid = true;
    // Check if OpenGL support is adequate before we get too far ahead
    QOffscreenSurface surf;
    surf.create();

    QOpenGLContext ctx;
    GLint version = 0;
    QString platform = "?";
    // Without a working context any OpenGL call crashes.
    if (ctx.create() && ctx.makeCurrent(&surf)) {
        QOpenGLFunctions *f = ctx.functions();
        f->glGetIntegerv(GL_MAJOR_VERSION, &version);
        platform = (const char*)f->glGetString(GL_VERSION);
        ctx.doneCurrent();
    }
    surf.destroy();
    if (version < 3) {
        QMessageBox msgBox(QMessageBox::Critical, tr("OpenGL Version Not Supported", "Title for message box warning users about not having adequate OpenGL support"), tr("Your system is currently using OpenGL %1. Kaiju Editor requires OpenGL 3.0+ to work. Now closing.").arg(platform), QFlag(0), this);
        msgBox.addButton(tr("OK"), QMessageBox::AcceptRole);
        msgBox.exec();
        QApplication::quit();
        isValid = false;
        return;
    }


    setWindowTitle(tr("Kaiju Editor", "Application title") + "[*]");
    setAcceptDrops(true);
    setFocusPolicy(Qt::StrongFocus);

    SourceFile::reset();
    _consoleWidget = new ConsoleWidget();

    createPages();
    createActions();
    // The animated 3D preview shares the window's drawing time, so it holds still for the
    // fraction of a second a group takes to slide.
    QPointer<ConsoleWidget> console(_consoleWidget);
    ContentPane::slideListener = [console](bool sliding) {
        if (console != nullptr) {
            console->setAnimated(!sliding);
        }
    };

    QScrollArea *preview = new QScrollArea();
    preview->setObjectName("preview");
    preview->setFrameShape(QFrame::NoFrame);
    preview->setAlignment(Qt::AlignCenter);
    preview->setWidget(_consoleWidget);

    QRect screen = QGuiApplication::primaryScreen()->availableGeometry();
    QSize size = QSize(1340, 880).boundedTo(screen.size());
    resize(size);
    move(screen.center() - QPoint(size.width() / 2, size.height() / 2));
    QSettings settings;

    if (_docked) {
        // As in Kame Editor: the window is only the console, on a see-through background, with
        // the panels docked at its sides. Kaiju's toolbar, tiles and status bar are left out; the
        // menus still hold everything.
        setObjectName("kame");
        setWindowFlags(windowFlags() | Qt::FramelessWindowHint);
        setAttribute(Qt::WA_TranslucentBackground);
        setAttribute(Qt::WA_StyledBackground);
        preview->setProperty("kame", true);
        setCentralWidget(preview);
        findChild<QToolBar*>()->hide();
        statusBar()->hide();
        setDockOptions(QMainWindow::AnimatedDocks | QMainWindow::AllowTabbedDocks | QMainWindow::AllowNestedDocks);
        setTabPosition(Qt::AllDockWidgetAreas, QTabWidget::North);
        resize(std::min(1600, screen.width()), std::min(screen.height(), _consoleWidget->height() + 40));
        move(screen.center() - QPoint(width() / 2, height() / 2));
        placeDocks();
        restoreGeometry(settings.value("window/geometry").toByteArray());
        restoreState(settings.value("window/docks").toByteArray());
        keepTabTitles();
    } else {
        _previewPanel = createPreviewPanel(preview);
        QSplitter *splitter = new QSplitter(Qt::Horizontal);
        splitter->setObjectName("main");
        splitter->addWidget(_pages);
        splitter->addWidget(_previewPanel);
        splitter->setStretchFactor(0, 1);
        splitter->setStretchFactor(1, 0);
        splitter->setChildrenCollapsible(false);

        QWidget *central = new QWidget();
        QHBoxLayout *layout = new QHBoxLayout(central);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(0);
        layout->addWidget(_nav);
        layout->addWidget(splitter, 1);
        setCentralWidget(central);
        splitter->setSizes(QList<int>() << 460 << size.width() - 600);

        restoreGeometry(settings.value("window/geometry").toByteArray());
        splitter->restoreState(settings.value("window/splitter").toByteArray());
        connect(splitter, &QSplitter::splitterMoved, this, [splitter]() {
            QSettings().setValue("window/splitter", splitter->saveState());
        });

        // The library needs the whole window; every other page keeps the console preview beside it.
        connect(_pages, &QStackedWidget::currentChanged, _previewPanel, [this](int page) { _previewPanel->setVisible(page != LIBRARY); });
    }

    resetHistory();
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &KameWidget::trackHistory);
    timer->start(300);

    showPage(_settingsWidget->autosaveFilesPending ? SETTINGS : INFO);
    updateStatus();
}

KameWidget::~KameWidget() {
}

void KameWidget::handleFocus(Qt::ApplicationState state) {
    if (_consoleWidget == nullptr) {
        return;
    }
    if (state == Qt::ApplicationInactive) {
        _consoleWidget->setAnimated(false);
        emit windowInactive();
    } else {
        _consoleWidget->setAnimated(true);
        emit windowActive();
    }
}

void KameWidget::saveWindowState() {
    QSettings().setValue("window/geometry", saveGeometry());
    if (_docked) {
        QSettings().setValue("window/docks", saveState());
    }
}

// A panel's title bar as in Kame Editor: the title on the left, float and close on the right,
// drawn the same way on every system and in the accent color.
static QWidget *createDockTitle(QDockWidget *dock) {
    QWidget *bar = new QWidget(dock);
    bar->setObjectName("docktitle");
    bar->setAttribute(Qt::WA_StyledBackground);
    QHBoxLayout *layout = new QHBoxLayout(bar);
    layout->setContentsMargins(8, 3, 4, 3);
    layout->setSpacing(2);
    QLabel *label = new QLabel(dock->windowTitle());
    label->setObjectName("docktitle");
    layout->addWidget(label, 1);
    auto button = [layout](const QString &tip) {
        QToolButton *button = new QToolButton();
        button->setObjectName("dockbutton");
        button->setToolTip(tip);
        button->setFocusPolicy(Qt::NoFocus);
        button->setAutoRaise(true);
        button->setFixedSize(18, 18);
        layout->addWidget(button);
        return button;
    };
    QToolButton *floatbutton = button(KameWidget::tr("Float or Dock"));
    QToolButton *closebutton = button(KameWidget::tr("Close"));
    QObject::connect(floatbutton, &QToolButton::clicked, dock, [dock]() { dock->setFloating(!dock->isFloating()); });
    QObject::connect(closebutton, &QToolButton::clicked, dock, &QDockWidget::close);
    QObject::connect(dock, &QWidget::windowTitleChanged, label, &QLabel::setText);
    auto showButtons = [dock, floatbutton, closebutton]() {
        floatbutton->setVisible(dock->features() & QDockWidget::DockWidgetFloatable);
        closebutton->setVisible(dock->features() & QDockWidget::DockWidgetClosable);
    };
    QObject::connect(dock, &QDockWidget::featuresChanged, bar, showButtons);
    showButtons();
    Appearance::follow(bar, [floatbutton, closebutton]() {
        auto tinted = [](const QString &path) {
            QImage picture = QImage(path).convertToFormat(QImage::Format_ARGB32_Premultiplied);
            QPainter painter(&picture);
            painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
            painter.fillRect(picture.rect(), Color::MAIN);
            painter.end();
            return QIcon(QPixmap::fromImage(picture));
        };
        floatbutton->setIcon(tinted(":/resources/dock/floatbutton.png"));
        closebutton->setIcon(tinted(":/resources/dock/closebutton.png"));
    });
    return bar;
}

EditorPage *KameWidget::addPage(const QString &title, QWidget *contents) {
    EditorPage *page = new EditorPage(contents);
    if (_docked) {
        QDockWidget *dock = new QDockWidget(title, this);
        // The name lets saveState() and restoreState() recognize the panel.
        dock->setObjectName("panel" + QString::number(_docks.size()));
        dock->setWidget(page);
        page->setFitsContents(true);
        dock->setTitleBarWidget(createDockTitle(dock));
        dock->setFeatures(QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable);
        connect(dock, &QDockWidget::dockLocationChanged, this, &KameWidget::keepTabTitles);
        connect(dock, &QDockWidget::topLevelChanged, this, &KameWidget::keepTabTitles);
        _docks << dock;
    } else {
        _pages->addWidget(page);
    }
    QListWidgetItem *item = new QListWidgetItem(title, _nav);
    item->setSizeHint(QSize(120, 40));
    return page;
}

void KameWidget::createPages() {
    _docked = QSettings().value("interface/layout").toString() == "panels";
    _nav = new QListWidget();
    _nav->setObjectName("nav");
    _nav->setFixedWidth(136);
    _nav->setFocusPolicy(Qt::NoFocus);
    _pages = new QStackedWidget();
    _pages->setMinimumWidth(400);

    _smdhWidget = new SMDHWidget();
    _textureWidget = new TextureWidget();
    _colorWidget = new ColorWidget();
    _audioWidget = new AudioWidget();
    _settingsWidget = new SettingsWidget();
    _aboutWidget = new AboutWidget();
    _libraryPage = new LibraryPage(this);

    _smdhWidget->setPage(addPage(tr("Theme Info"), _smdhWidget->contents()));
    _textureWidget->setPage(addPage(tr("Textures"), _textureWidget->contents()));
    _colorWidget->setPage(addPage(tr("Colors"), createColorsPage()));
    _audioWidget->setPage(addPage(tr("Audio"), _audioWidget->contents()));
    addPage(tr("Library"), _libraryPage);
    addPage(tr("Settings"), _settingsWidget);
    addPage(tr("Help"), createHelpPage());
    addPage(tr("About"), _aboutWidget);

    // Start each page with its first group open.
    const QList<AccordionWidget*> groups = {_smdhWidget, _textureWidget, _colorWidget, _audioWidget};
    for (AccordionWidget *group : groups) {
        group->contents()->getContentPane(0)->openContentPane();
    }

    connect(_nav, &QListWidget::currentRowChanged, this, &KameWidget::showPage);

    // The buttons on the console switch pages.
    QList<QPair<ConsoleButton*, int>> buttons;
    buttons << qMakePair(_consoleWidget->smdhButton(), int(INFO)) << qMakePair(_consoleWidget->texturesButton(), int(TEXTURES))
        << qMakePair(_consoleWidget->colorsButton(), int(COLORS)) << qMakePair(_consoleWidget->audioButton(), int(AUDIO));
    for (const auto &entry : buttons) {
        int page = entry.second;
        connect(entry.first, &QAbstractButton::clicked, this, [this, page]() { togglePage(page); });
        if (_docked) {
            // Lit while its panel can be seen, as in Kame Editor.
            connect(_docks[page], &QDockWidget::visibilityChanged, entry.first, [entry](bool visible) { entry.first->setChecked(visible); });
        } else {
            connect(_pages, &QStackedWidget::currentChanged, entry.first, [entry](int current) { entry.first->setChecked(current == entry.second); });
        }
    }
    ConsolePad *pad = _consoleWidget->pad();
    connect(pad->up(), &QAbstractButton::clicked, this, [this]() { togglePage(ABOUT); });
    connect(pad->down(), &QAbstractButton::clicked, this, [this]() { togglePage(SETTINGS); });
    connect(pad->right(), &QAbstractButton::clicked, this, [this]() { togglePage(HELP); });
    connect(pad->left(), &QAbstractButton::toggled, this, [this](bool hidden) {
        if (!_docked) {
            _pages->setVisible(!hidden);
            _nav->setVisible(!hidden);
            return;
        }
        // As in Kame Editor, the lock holds the panels where they are.
        const QDockWidget::DockWidgetFeatures features = hidden ? QDockWidget::NoDockWidgetFeatures
            : QDockWidget::DockWidgetClosable | QDockWidget::DockWidgetMovable | QDockWidget::DockWidgetFloatable;
        for (QDockWidget *dock : _docks) {
            dock->setFeatures(features);
        }
    });
    if (_docked) {
        const QList<QPair<QAbstractButton*, int>> directions = {{pad->up(), ABOUT}, {pad->down(), SETTINGS}, {pad->right(), HELP}};
        for (const auto &direction : directions) {
            QAbstractButton *button = direction.first;
            connect(_docks[direction.second], &QDockWidget::visibilityChanged, button, [button](bool visible) { button->setChecked(visible); });
        }
    } else {
        connect(_pages, &QStackedWidget::currentChanged, pad, [pad](int current) {
            pad->up()->setChecked(current == ABOUT);
            pad->down()->setChecked(current == SETTINGS);
            pad->right()->setChecked(current == HELP);
        });
    }

    ConsoleMenu *menu = _consoleWidget->consoleMenu();
    connect(_smdhWidget, &SMDHWidget::smdhRequiredFieldsChanged, menu, &ConsoleMenu::checkSourceFile);
    connect(this, &KameWidget::windowActive, _smdhWidget, &SMDHWidget::onActive);

    connect(menu, &ConsoleMenu::resetSource, _settingsWidget, &SettingsWidget::resetPath);
    connect(menu, &ConsoleMenu::resetSource, _smdhWidget, &SMDHWidget::resetFields);
    connect(menu, &ConsoleMenu::resetSource, _textureWidget, &TextureWidget::reset);
    connect(menu, &ConsoleMenu::resetSource, _colorWidget, &ColorWidget::reset);
    connect(menu, &ConsoleMenu::resetSource, _audioWidget, &AudioWidget::reset);
    connect(menu, &ConsoleMenu::sourceLoaded, _settingsWidget, &SettingsWidget::updatePath);
    connect(menu, &ConsoleMenu::deployPathSelected, _settingsWidget, &SettingsWidget::updatePath);
    connect(menu, &ConsoleMenu::sourceLoaded, _smdhWidget, &SMDHWidget::loadFields);
    connect(menu, &ConsoleMenu::sourceLoaded, _textureWidget, &TextureWidget::load);
    connect(menu, &ConsoleMenu::sourceLoaded, _colorWidget, &ColorWidget::load);
    connect(menu, &ConsoleMenu::sourceLoaded, _audioWidget, &AudioWidget::load);
    // These must come after the page connections above, so the pages are filled in first.
    connect(menu, &ConsoleMenu::resetSource, this, &KameWidget::resetHistory);
    connect(menu, &ConsoleMenu::sourceLoaded, this, &KameWidget::resetHistory);
    connect(menu, &ConsoleMenu::themeFileChanged, this, &KameWidget::onThemeFileChanged);
    QSettings settings;
    if (settings.contains("kame-tools/available") && settings.contains("kame-tools/nodither")) {
        _textureWidget->onKameTools();
        _smdhWidget->onKameTools();
    }
    connect(menu, &ConsoleMenu::kameToolsCheckComplete, _textureWidget, &TextureWidget::onKameTools);
    connect(menu, &ConsoleMenu::kameToolsCheckComplete, _smdhWidget, &SMDHWidget::onKameTools);

    connect(_settingsWidget, &SettingsWidget::bgmAutoplayChanged, _audioWidget, &AudioWidget::enableBGMAutoplay);
    connect(_settingsWidget, &SettingsWidget::skinChanged, _consoleWidget, &ConsoleWidget::setSkinId);
    // A larger skin may not fit where the previous one did: check again once the preview has its new size.
    connect(_settingsWidget, &SettingsWidget::skinChanged, this, [this](const QString &skin) {
        QTimer::singleShot(300, this, [this, skin]() { offerSmallerInterface(skin); });
    });
    connect(_settingsWidget, &SettingsWidget::layoutChanged, this, [this]() {
        QMessageBox box(QMessageBox::Question, tr("Window Layout"), tr("The new layout applies the next time Kaiju starts."), QMessageBox::NoButton, this);
        QPushButton *now = box.addButton(tr("Restart Now"), QMessageBox::AcceptRole);
        box.addButton(tr("Later"), QMessageBox::RejectRole);
        box.exec();
        if (box.clickedButton() == now && _consoleWidget->checkQuit()) {
            restart();
        }
    });
    connect(_settingsWidget, &SettingsWidget::autosaveChanged, menu, &ConsoleMenu::autosaveChanged);
    connect(_settingsWidget, &SettingsWidget::folderLetterChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::onFolderLetterChanged);
    connect(_settingsWidget, &SettingsWidget::autosaveRestored, menu, &ConsoleMenu::restoreAutosave);
    connect(_settingsWidget, &SettingsWidget::deployTypeChanged, menu, &ConsoleMenu::changeDeployType);
    connect(_settingsWidget, &SettingsWidget::restart, _consoleWidget, &ConsoleWidget::onRestart);
    connect(menu, &ConsoleMenu::autosaveDeleted, _settingsWidget, &SettingsWidget::autosaveDeleted);

    connectColorWidget(_colorWidget);
    connectTextureWidget(_textureWidget);
    connectAudioWidget(_audioWidget);
}

QWidget *KameWidget::createColorsPage() {
    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(new ColorTools(this, _colorWidget));
    layout->addWidget(_colorWidget->contents(), 1);
    return page;
}

QWidget *KameWidget::createHelpPage() {
    QLabel *text = new QLabel(tr("<h2>Working with Kaiju Editor</h2>"
        "<p>Pick a page in the sidebar, or use the four buttons on the console preview. Hover over anything for a tooltip.</p>"
        "<h3>Preview</h3><p>Click icons and buttons as you would on the console.<br>"
        "<b>Arrow keys</b> move the cursor, <b>Page Up / Down</b> flip pages, <b>+ / -</b> zoom, <b>Enter</b> opens, <b>Esc</b> goes back.</p>"
        "<h3>Drag and drop</h3><p>Drop an image on the top or bottom screen to use it as that wallpaper. "
        "Drop a theme source (.rc) or theme ZIP anywhere to open it.</p>"
        "<h3>Editing</h3><p>Every change can be undone from the Edit menu. Right-click a color group header to copy or paste its colors.</p>"));
    text->setWordWrap(true);
    text->setAlignment(Qt::AlignTop);

    QPushButton *docs = new QPushButton(tr("Texture and theme documentation"));
    connect(docs, &QPushButton::clicked, this, []() { QDesktopServices::openUrl(QUrl("https://gitlab.com/beelzy/kame-editor/-/wikis/home")); });
    QPushButton *templates = new QPushButton(tr("Download texture templates..."));
    connect(templates, &QPushButton::clicked, this, [this]() {
        QString path = QFileDialog::getSaveFileName(this, tr("Download Texture Templates..."), "kaiju-editor_templates.zip", tr("Zip archive (*.zip)"));
        if (path.isEmpty()) {
            return;
        }
        QFile::remove(path);
        if (!QFile::copy(":/templates/kame-editor_templates.zip", path)) {
            QMessageBox::critical(this, tr("File Write Error"), tr("Unable to write the texture templates file."));
        }
    });

    QWidget *page = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(page);
    layout->addWidget(text);
    layout->addWidget(docs);
    layout->addWidget(templates);
    layout->addStretch();
    return page;
}

void KameWidget::createActions() {
    ConsoleMenu *menu = _consoleWidget->consoleMenu();
    QToolBar *toolbar = addToolBar(tr("Main"));
    toolbar->setObjectName("toolbar");
    toolbar->setMovable(false);
    toolbar->setFloatable(false);
    toolbar->setContextMenuPolicy(Qt::PreventContextMenu);
    toolbar->setToolButtonStyle(Qt::ToolButtonTextOnly);

    auto action = [this](QMenu *target, const QString &text, const QKeySequence &shortcut, std::function<void()> run) {
        QAction *a = target->addAction(text);
        a->setShortcut(shortcut);
        a->setMenuRole(QAction::NoRole);
        connect(a, &QAction::triggered, this, run);
        return a;
    };

    QMenu *file = menuBar()->addMenu(tr("&File"));
    QAction *newAction = action(file, tr("New Theme"), QKeySequence::New, [menu]() { menu->newTheme(); });
    QAction *openAction = action(file, tr("Open..."), QKeySequence::Open, [menu]() { menu->openTheme(); });
    _recentMenu = file->addMenu(tr("Open Recent"));
    action(file, tr("Import Theme ZIP or Folder..."), QKeySequence("Ctrl+I"), [menu]() { menu->importTheme(); });
    action(file, tr("Open from the Web..."), QKeySequence("Ctrl+Shift+O"), [this]() { WebThemes(this).exec(); });
    file->addSeparator();
    QAction *saveAction = action(file, tr("Save"), QKeySequence::Save, [menu]() { menu->saveTheme(); });
    action(file, tr("Save As..."), QKeySequence::SaveAs, [menu]() { menu->saveThemeAs(); });
    file->addSeparator();
    QAction *deployAction = action(file, tr("Deploy"), QKeySequence("Ctrl+D"), [menu]() { menu->deployTheme(); });
    QAction *exportAction = action(file, tr("Export Theme ZIP..."), QKeySequence("Ctrl+E"), [menu]() { menu->exportTheme(false); });
    action(file, tr("Export Theme Folder..."), QKeySequence(), [menu]() { menu->exportTheme(true); });
    action(file, tr("Save Preview Image..."), QKeySequence(), [this]() { savePreviewImage(); });
    QAction *sendAction = action(file, tr("Send to 3DS..."), QKeySequence("Ctrl+Shift+S, Ctrl+Shift+S"), [this]() { SendToConsole(this).exec(); });
    sendAction->setShortcut(QKeySequence("Ctrl+T"));
    file->addSeparator();
    action(file, tr("Show in File Manager"), QKeySequence(), [this]() { showInFileManager(); });
    QAction *quit = action(file, tr("Quit"), QKeySequence::Quit, [this]() { close(); });
    quit->setMenuRole(QAction::QuitRole);

    QMenu *themezer = menuBar()->addMenu(tr("&Themezer"));
    action(themezer, tr("Search Themezer..."), QKeySequence("Ctrl+Shift+F"), [this]() { ThemezerDialog(this).exec(); });
    action(themezer, tr("Upload to Themezer..."), QKeySequence("Ctrl+U"), [this]() { ThemezerDialog(this, ThemezerDialog::UPLOAD).exec(); });
    action(themezer, tr("Install on 3DS with QR Code..."), QKeySequence(), [this]() { ThemezerDialog(this, ThemezerDialog::INSTALL).exec(); });

    QMenu *edit = menuBar()->addMenu(tr("&Edit"));
    _undoAction = action(edit, tr("Undo"), QKeySequence::Undo, [this]() { undo(); });
    _redoAction = action(edit, tr("Redo"), QKeySequence::Redo, [this]() { redo(); });
    edit->addSeparator();
    action(edit, tr("Auto Colors..."), QKeySequence("Ctrl+Shift+A"), [this]() { AutoColors::run(this); });

    edit->addSeparator();
    action(edit, tr("Import Colors or Flags..."), QKeySequence(), [this]() { Extras::importSettings(this); });
    action(edit, tr("Export Colors..."), QKeySequence(), [this]() { Extras::exportSettings(this, false); });
    action(edit, tr("Export Flags..."), QKeySequence(), [this]() { Extras::exportSettings(this, true); });

    QMenu *image = menuBar()->addMenu(tr("&Image"));
    action(image, tr("Both Screens, One Picture..."), QKeySequence("Ctrl+Shift+B"), [this]() { Extras::importBothScreens(this); });
    action(image, tr("Export Both Screens as One Picture..."), QKeySequence(), [this]() { Extras::exportBothScreens(this); });

    QMenu *music = menuBar()->addMenu(tr("&Sound"));
    action(music, tr("Convert Audio..."), QKeySequence(), [this]() { showPage(AUDIO); });
    action(music, tr("Export Music..."), QKeySequence(), [this]() { Extras::exportMusic(this); });
    action(music, tr("Remove Background Music"), QKeySequence(), [this]() { applyEdit([]() { SourceFile::bgm.clear(); }); });
    music->addSeparator();
    action(music, tr("Import Sound Effect Set..."), QKeySequence(), [this]() { Extras::importSoundSet(this); });
    action(music, tr("Export Sound Effects..."), QKeySequence(), [this]() { Extras::exportSoundSet(this); });

    QMenu *view = menuBar()->addMenu(tr("&View"));
    for (int i = 0; i < _nav->count(); i++) {
        action(view, _nav->item(i)->text(), QKeySequence(QString("Ctrl+%1").arg(i + 1)), [this, i]() { showPage(i); });
    }

    if (_docked) {
        action(view, tr("Reset Panel Layout"), QKeySequence(), [this]() {
            for (QDockWidget *dock : _docks) {
                removeDockWidget(dock);
            }
            placeDocks();
        });
    }

    view->addSeparator();
    _muteAction = view->addAction(tr("Mute Preview Sounds"));
    _muteAction->setIconText(tr("Mute"));
    QAction *mute = _muteAction;
    mute->setCheckable(true);
    mute->setChecked(QSettings().value("preview/mute").toBool());
    connect(mute, &QAction::toggled, this, [](bool muted) { QSettings().setValue("preview/mute", muted); });
    _lidAction = action(view, tr("Open Lid (play sound)"), QKeySequence("Ctrl+L"), [this]() { _audioWidget->picker("resume")->play(); });
    _lidAction->setIconText(tr("Open Lid"));

    QMenu *help = menuBar()->addMenu(tr("&Help"));
    action(help, tr("Check for Updates..."), QKeySequence(), [this]() { checkForUpdates(false); });
    QAction *startup = help->addAction(tr("Check for Updates at Start"));
    startup->setCheckable(true);
    startup->setChecked(QSettings().value("update/check", true).toBool());
    connect(startup, &QAction::toggled, this, [](bool enabled) { QSettings().setValue("update/check", enabled); });
    QAction *discord = help->addAction(tr("Show Activity on Discord"));
    discord->setCheckable(true);
    discord->setChecked(QSettings().value("discord/presence", true).toBool());
    _presence = new DiscordPresence(this);
    connect(discord, &QAction::toggled, this, [this](bool enabled) {
        QSettings().setValue("discord/presence", enabled);
        _presence->setEnabled(enabled);
    });
    _presence->setEnabled(discord->isChecked());

    toolbar->addAction(newAction);
    toolbar->addAction(openAction);
    toolbar->addAction(saveAction);
    toolbar->addSeparator();
    toolbar->addAction(_undoAction);
    toolbar->addAction(_redoAction);
    QWidget *spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolbar->addWidget(spacer);
    toolbar->addAction(deployAction);
    toolbar->addAction(exportAction);
    toolbar->addAction(sendAction);

    _pathStatus = new PathLabel();
    _pathStatus->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Preferred);
    _sizeStatus = new QLabel();
    _sizeStatus->setTextFormat(Qt::RichText);
    statusBar()->addWidget(_pathStatus, 1);
    statusBar()->addPermanentWidget(_sizeStatus);

    updateRecentMenu();
}

// Kame Editor's arrangement: about, theme info and audio stacked on the left, textures and colors
// on the right, and settings in a window of its own. The library and help, which Kame Editor did
// not have, start as hidden windows.
void KameWidget::placeDocks() {
    const QList<QPair<Qt::DockWidgetArea, QList<int>>> sides = {{Qt::LeftDockWidgetArea, {ABOUT, SETTINGS, INFO, AUDIO}}, {Qt::RightDockWidgetArea, {TEXTURES, COLORS}}, {Qt::LeftDockWidgetArea, {LIBRARY, HELP}}};
    for (const auto &side : sides) {
        for (int page : side.second) {
            QDockWidget *dock = _docks[page];
            addDockWidget(side.first, dock, Qt::Vertical);
            dock->setFloating(page == SETTINGS || page == LIBRARY || page == HELP);
            dock->setVisible(page != LIBRARY && page != HELP);
        }
    }
    _docks[LIBRARY]->resize(900, 620);
    _docks[HELP]->resize(520, 620);
    _docks[SETTINGS]->resize(420, 620);
    // Sizes only take hold once the window is laid out.
    QTimer::singleShot(0, this, [this]() {
        // The console keeps its full size; the panels share what is left beside it.
        const int side = std::max(300, (width() - _consoleWidget->width() - 40) / 2);
        resizeDocks({_docks[INFO], _docks[TEXTURES]}, {side, side}, Qt::Horizontal);
        const int tall = height();
        resizeDocks({_docks[ABOUT], _docks[INFO], _docks[AUDIO]}, {tall / 6, tall / 2, tall / 3}, Qt::Vertical);
    });
    keepTabTitles();
}

// Qt shortens tab titles to fit ("Tex..."); scrolling the tabs keeps them readable. Tab bars are
// made whenever panels are tabbed together, so this runs again after every move.
void KameWidget::keepTabTitles() {
    QTimer::singleShot(0, this, [this]() {
        for (QTabBar *bar : findChildren<QTabBar*>(Qt::FindDirectChildrenOnly)) {
            bar->setElideMode(Qt::ElideNone);
            bar->setUsesScrollButtons(true);
        }
    });
}

void KameWidget::togglePage(int page) {
    QDockWidget *dock = _docks.value(page);
    if (_docked && dock != nullptr && dock->isVisible()) {
        dock->close();
        return;
    }
    showPage(page);
}

void KameWidget::showPage(int page) {
    if (_docked) {
        if (QDockWidget *dock = _docks.value(page)) {
            dock->show();
            dock->raise();
        }
        return;
    }
    // Choosing a page brings the editor back if it was hidden.
    _consoleWidget->pad()->left()->setChecked(false);
    _pages->setCurrentIndex(page);
    QSignalBlocker blocker(_nav);
    _nav->setCurrentRow(page);
}

// Undo works by watching the theme model: any change, from any page, becomes one step.
void KameWidget::trackHistory() {
    updateStatus();
    // Wait for drags and open dialogs to finish, so one gesture is one step.
    if (QGuiApplication::mouseButtons() != Qt::NoButton || QApplication::activeModalWidget() != nullptr) {
        return;
    }
    QByteArray now = SourceFile::snapshot();
    if (now == _current) {
        return;
    }
    // Right after loading, pages (audio especially) are still filling in the model.
    if (_settle.isValid() && _settle.elapsed() < 1200) {
        if (_saved == _current) {
            _saved = now;
            SourceFile::recentlyModified = false;
        }
        _current = now;
        return;
    }
    _undoStack.append(_current);
    if (_undoStack.size() > HISTORY_LIMIT) {
        _undoStack.removeFirst();
    }
    _redoStack.clear();
    _current = now;
    SourceFile::recentlyModified = _current != _saved;
    updateStatus();
}

void KameWidget::resetHistory() {
    _undoStack.clear();
    _redoStack.clear();
    _current = SourceFile::snapshot();
    _saved = _current;
    _settle.start();
}

void KameWidget::onThemeFileChanged() {
    QString path = _consoleWidget->consoleMenu()->themePath();
    if (!SourceFile::recentlyModified) {
        _current = SourceFile::snapshot();
        _saved = _current;
    }
    if (!path.isEmpty() && !path.startsWith(SettingsWidget::tempFolder())) {
        QSettings settings;
        QStringList recent = settings.value("recent").toStringList();
        recent.removeAll(path);
        recent.prepend(path);
        settings.setValue("recent", QStringList(recent.mid(0, 10)));
        updateRecentMenu();
    }
    updateStatus();
}

void KameWidget::undo() {
    trackHistory();
    if (_undoStack.isEmpty()) {
        return;
    }
    _redoStack.append(_current);
    _current = _undoStack.takeLast();
    reloadFromModel();
}

void KameWidget::redo() {
    trackHistory();
    if (_redoStack.isEmpty()) {
        return;
    }
    _undoStack.append(_current);
    _current = _redoStack.takeLast();
    reloadFromModel();
}

void KameWidget::applyEdit(const std::function<void()> &edit) {
    trackHistory();
    QByteArray previous = SourceFile::snapshot();
    edit();
    QByteArray now = SourceFile::snapshot();
    if (now == previous) {
        return;
    }
    _undoStack.append(previous);
    _redoStack.clear();
    _current = now;
    reloadFromModel();
}

void KameWidget::reloadFromModel() {
    bool atSaved = _current == _saved;
    SourceFile::restore(_current);
    _smdhWidget->loadFields();
    _textureWidget->load();
    _colorWidget->load();
    _audioWidget->load();
    _settingsWidget->updatePath();
    _consoleWidget->consoleMenu()->checkSourceFile();
    // Loading the pages normalises a few values; treat the result as the current step.
    _current = SourceFile::snapshot();
    if (atSaved) {
        _saved = _current;
    }
    SourceFile::recentlyModified = _current != _saved;
    _settle.start();
    updateStatus();
}

PreviewPanel *KameWidget::createPreviewPanel(QWidget *preview) {
    PreviewPanel *panel = new PreviewPanel(preview, _consoleWidget, _audioWidget->picker("bgm"), _muteAction, _lidAction);
    auto wallpaper = [this](bool top) {
        return [this, top](const QString &path) {
            showPage(TEXTURES);
            _textureWidget->applyWallpaper(path, top);
        };
    };
    auto icon = [this](TextureWidget::Slot slot) {
        return [this, slot](const QString &path) {
            showPage(TEXTURES);
            _textureWidget->applyIcon(path, slot);
        };
    };
    panel->addTile(new DropTile(DropTile::TOP, tr("Top"), []() { return SourceFile::topdraw >= 2 ? SourceFile::toptexture.value(SourceFile::topdraw == 3 ? SourceFile::topframe : 0) : QString(); }, wallpaper(true)));
    panel->addTile(new DropTile(DropTile::BOTTOM, tr("Bottom"), []() { return SourceFile::bottomdraw == 2 ? SourceFile::bottomtexture.value(SourceFile::bottomframe) : QString(); }, wallpaper(false)));
    panel->addTile(new DropTile(DropTile::BOTH, tr("Both"), []() { return QString(); }, [this](const QString &path) { Extras::importBothScreens(this, path); }));
    panel->addTile(new DropTile(DropTile::LARGE_ICON, tr("Large icon"), []() { return SourceFile::fileicons.value(0); }, icon(TextureWidget::Slot::FILE_LARGE)));
    panel->addTile(new DropTile(DropTile::SMALL_ICON, tr("Small icon"), []() { return SourceFile::fileicons.value(1); }, icon(TextureWidget::Slot::FILE_SMALL)));
    panel->addTile(new DropTile(DropTile::FOLDER, tr("Folder"), []() { return SourceFile::foldericons.value(0); }, icon(TextureWidget::Slot::FOLDER_CLOSED)));
    panel->addTile(new DropTile(DropTile::OPEN_FOLDER, tr("Open folder"), []() { return SourceFile::foldericons.value(1); }, icon(TextureWidget::Slot::FOLDER_OPEN)));
    return panel;
}

void KameWidget::updateStatus() {
    if (_previewPanel != nullptr) {
        _previewPanel->refresh();
    }
    QString path = _consoleWidget->consoleMenu()->themePath();
    bool modified = SourceFile::recentlyModified;
    setWindowModified(modified);
    setWindowFilePath(path);
    if (_presence != nullptr) {
        _presence->setTheme(path, modified);
    }
    _pathStatus->setText((path.isEmpty() ? tr("Untitled theme (not saved)") : QDir::toNativeSeparators(path)) + (modified ? tr("  \u2022 unsaved changes") : QString()));
    _undoAction->setEnabled(!_undoStack.isEmpty());
    _redoAction->setEnabled(!_redoStack.isEmpty());

    auto size = [](const QString &file) { QFileInfo info(file); return info.isFile() ? info.size() : 0; };
    qint64 bgm = size(SourceFile::bgm);
    qint64 sfx = 0;
    for (const QString &file : SourceFile::sfxes) {
        sfx += size(file);
    }
    auto part = [](const QString &name, qint64 value, int limit) {
        QString text = QString("%1 %2 / %3 KB").arg(name).arg(value / 1024).arg(limit / 1024);
        return value > limit ? "<span style='color:#ffa94d'>" + text + "</span>" : text;
    };
    _sizeStatus->setText(part(tr("Music"), bgm, BGM_LIMIT) + "&nbsp;&nbsp;&nbsp;" + part(tr("Sound effects"), sfx, SFX_LIMIT));
}

void KameWidget::updateRecentMenu() {
    _recentMenu->clear();
    const QStringList recent = QSettings().value("recent").toStringList();
    for (const QString &path : recent) {
        QAction *entry = _recentMenu->addAction(QDir::toNativeSeparators(path));
        entry->setMenuRole(QAction::NoRole);
        connect(entry, &QAction::triggered, this, [this, path]() {
            if (QFile::exists(path)) {
                openAny(path);
                return;
            }
            QSettings settings;
            QStringList list = settings.value("recent").toStringList();
            list.removeAll(path);
            settings.setValue("recent", list);
            QMetaObject::invokeMethod(this, [this]() { updateRecentMenu(); }, Qt::QueuedConnection);
        });
    }
    if (!recent.isEmpty()) {
        _recentMenu->addSeparator();
        connect(_recentMenu->addAction(tr("Clear List")), &QAction::triggered, this, [this]() {
            QSettings().remove("recent");
            QMetaObject::invokeMethod(this, [this]() { updateRecentMenu(); }, Qt::QueuedConnection);
        });
    }
    _recentMenu->setEnabled(!recent.isEmpty());
}

void KameWidget::showInFileManager() {
    QString path = _consoleWidget->consoleMenu()->themePath();
    if (path.isEmpty()) {
        statusBar()->showMessage(tr("Save the theme first."), 4000);
        return;
    }
#ifdef Q_OS_MACOS
    QProcess::startDetached("open", QStringList() << "-R" << path);
#else
    QDesktopServices::openUrl(QUrl::fromLocalFile(QFileInfo(path).absolutePath()));
#endif
}

void KameWidget::savePreviewImage() {
    QString both = tr("Both screens (*.png)");
    QString top = tr("Top screen (*.png)");
    QString bottom = tr("Bottom screen (*.png)");
    QString filter = both;
    QString path = QFileDialog::getSaveFileName(this, tr("Save Preview Image..."), "preview.png", both + ";;" + top + ";;" + bottom, &filter);
    if (path.isEmpty()) {
        return;
    }
    QPixmap preview = _consoleWidget->capturePreview();
    if (filter == top) {
        preview = preview.copy(0, 0, Preview::TOP_SCREEN_WIDTH, Preview::TOP_SCREEN_HEIGHT);
    } else if (filter == bottom) {
        preview = preview.copy((Preview::TOP_SCREEN_WIDTH - Preview::BOTTOM_SCREEN_WIDTH) / 2, Preview::TOP_SCREEN_HEIGHT,
                               Preview::BOTTOM_SCREEN_WIDTH, Preview::BOTTOM_SCREEN_HEIGHT);
    }
    if (!preview.save(path, "PNG")) {
        QMessageBox::warning(this, tr("File Write Error"), tr("The preview image could not be written."));
    }
}

void KameWidget::openAny(const QString &path) {
    QString lower = path.toLower();
    if (lower.endsWith(".rc") || lower.endsWith(".autosave")) {
        _consoleWidget->consoleMenu()->openPath(path);
    } else if (lower.endsWith(".zip") || QFileInfo(path).isDir()) {
        _consoleWidget->consoleMenu()->importTheme(path);
    } else {
        statusBar()->showMessage(tr("Drop images onto one of the two preview screens."), 5000);
    }
}

void KameWidget::dragEnterEvent(QDragEnterEvent *event) {
    if (event->mimeData()->hasUrls() && event->mimeData()->urls().first().isLocalFile()) {
        event->acceptProposedAction();
    }
}

void KameWidget::dropEvent(QDropEvent *event) {
    QString path = event->mimeData()->urls().first().toLocalFile();
    event->acceptProposedAction();
    QString suffix = QFileInfo(path).suffix().toLower();
    if (suffix == "png" || suffix == "jpg" || suffix == "jpeg" || suffix == "bmp" || suffix == "gif" || suffix == "webp") {
        QPoint position = event->position().toPoint();
        auto contains = [this, position](QWidget *widget) {
            return QRect(widget->mapTo(this, QPoint()), widget->size()).contains(position);
        };
        bool top = contains(_consoleWidget->topview());
        if (top || contains(_consoleWidget->bottomwidget())) {
            showPage(TEXTURES);
            // Return from the drop handler first: applying may open a dialog.
            QTimer::singleShot(0, this, [this, path, top]() { _textureWidget->applyWallpaper(path, top); });
            return;
        }
    }
    QTimer::singleShot(0, this, [this, path]() { openAny(path); });
}

void KameWidget::keyPressEvent(QKeyEvent *event) {
    BottomWidget *bottom = _consoleWidget->bottomwidget();
    bool inFolder = bottom->folderbackbutton()->isVisible();
    GridWidget *grid = inFolder ? bottom->foldergrid() : bottom->gridwidget();
    switch (event->key()) {
        case Qt::Key_Left: grid->moveSelection(-1, 0); break;
        case Qt::Key_Right: grid->moveSelection(1, 0); break;
        case Qt::Key_Up: grid->moveSelection(0, -1); break;
        case Qt::Key_Down: grid->moveSelection(0, 1); break;
        case Qt::Key_PageUp: grid->scrollLeft(); break;
        case Qt::Key_PageDown: grid->scrollRight(); break;
        case Qt::Key_Plus:
        case Qt::Key_Equal: grid->zoomIn(); break;
        case Qt::Key_Minus: grid->zoomOut(); break;
        case Qt::Key_Return:
        case Qt::Key_Enter: bottom->openclosewidget()->flexButtonClicked(); break;
        case Qt::Key_Escape:
            if (inFolder) {
                bottom->folderbackbutton()->click();
            }
            break;
        default:
            QMainWindow::keyPressEvent(event);
    }
}

void KameWidget::connectColorWidget(ColorWidget* colorWidget) {
    connect(colorWidget->colorSwatch("cursor", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->cursor(), &CursorWidget::setDarkColor);
    connect(colorWidget->colorSwatch("cursor", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->cursor(), &CursorWidget::setMainColor);
    connect(colorWidget->colorSwatch("cursor", "glow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->cursor(), &CursorWidget::setGlowColor);
    connect(colorWidget->colorSwatch("cursor", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->cursor(), &CursorWidget::setLightColor);
    connect(colorWidget, &ColorWidget::cursorColorChanged, _consoleWidget->bottomwidget()->cursor(), &CursorWidget::updateColors);

    connect(colorWidget->colorSwatch("folder", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFolderDarkColor);
    connect(colorWidget->colorSwatch("folder", "dark"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setFolderDarkColor);
    connect(colorWidget->colorSwatch("folder", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFolderMainColor);
    connect(colorWidget->colorSwatch("folder", "main"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setFolderMainColor);
    connect(colorWidget->colorSwatch("folder", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFolderLightColor);
    connect(colorWidget->colorSwatch("folder", "light"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setFolderLightColor);
    // unused?
    //connect(colorWidget->colorSwatch("folder", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFolderShadowColor);
    connect(colorWidget, &ColorWidget::folderColorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::updateFolderColors);
    connect(colorWidget, &ColorWidget::folderColorChanged, _consoleWidget->topview(), &TopView::updateFolderColors);

    connect(colorWidget->colorSwatch("file", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFileDarkColor);
    connect(colorWidget->colorSwatch("file", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFileMainColor);
    connect(colorWidget->colorSwatch("file", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setFileDarkColor);
    connect(colorWidget->colorSwatch("file", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setFileMainColor);
    connect(colorWidget->colorSwatch("file", "main"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setFileColor);
    connect(colorWidget->colorSwatch("file", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFileLightColor);
    connect(colorWidget->colorSwatch("file", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setFileShadowColor);
    connect(colorWidget->colorSwatch("file", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setFileLightColor);
    connect(colorWidget->colorSwatch("file", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setFileShadowColor);
    connect(colorWidget, &ColorWidget::fileColorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::updateFileColors);
    connect(colorWidget, &ColorWidget::fileColorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::updateFileColors);
    connect(colorWidget, &ColorWidget::fileColorChanged, _consoleWidget->topview(), &TopView::updateFileColors);

    connect(colorWidget->colorSwatch("open", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setDarkColor);
    connect(colorWidget->colorSwatch("open", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setMainColor);
    connect(colorWidget->colorSwatch("open", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setLightColor);
    connect(colorWidget->colorSwatch("open", "textshadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setTextShadowColor);
    connect(colorWidget->colorSwatch("open", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setTextMainColor);
    connect(colorWidget->colorSwatch("open", "textselected"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setTextSelectedColor);
    connect(colorWidget->slider("open"), &KameSlider::valueChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setTextShadowPos);

    connect(colorWidget->colorSwatch("close", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseDarkColor);
    connect(colorWidget->colorSwatch("close", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseMainColor);
    connect(colorWidget->colorSwatch("close", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseLightColor);
    connect(colorWidget->colorSwatch("close", "textshadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseTextShadowColor);
    connect(colorWidget->colorSwatch("close", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseTextMainColor);
    connect(colorWidget->colorSwatch("close", "textselected"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseTextSelectedColor);
    connect(colorWidget->slider("close"), &KameSlider::valueChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::setCloseTextShadowPos);

    connect(colorWidget, &ColorWidget::opencloseColorChanged, _consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::updateColors);

    connect(colorWidget->colorSwatch("folderbackbutton", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setDarkColor);
    connect(colorWidget->colorSwatch("folderbackbutton", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setMainColor);
    connect(colorWidget->colorSwatch("folderbackbutton", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setLightColor);
    connect(colorWidget->colorSwatch("folderbackbutton", "textshadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setTextShadowColor);
    connect(colorWidget->colorSwatch("folderbackbutton", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setTextMainColor);
    connect(colorWidget->colorSwatch("folderbackbutton", "textselected"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setTextSelectedColor);
    connect(colorWidget->slider("folderbackbutton"), &KameSlider::valueChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::setTextShadowPos);

    connect(colorWidget, &ColorWidget::folderbackbuttonColorChanged, _consoleWidget->bottomwidget()->folderbackbutton(), &FolderBackButton::updateColors);

    connect(colorWidget->colorSwatch("arrowbuttonbase", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowDarkColor);
    connect(colorWidget->colorSwatch("arrowbuttonbase", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowMainColor);
    connect(colorWidget->colorSwatch("arrowbuttonbase", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowLightColor);
    connect(colorWidget, &ColorWidget::arrowbuttonbaseColorChanged, _consoleWidget->bottomwidget(), &BottomWidget::updateArrowBaseColors);

    connect(colorWidget->colorSwatch("arrowbuttonarrow", "border"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowBorderColor);
    connect(colorWidget->colorSwatch("arrowbuttonarrow", "unpressed"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowUnpressedColor);
    connect(colorWidget->colorSwatch("arrowbuttonarrow", "pressed"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setArrowPressedColor);
    connect(colorWidget, &ColorWidget::arrowbuttonarrowColorChanged, _consoleWidget->bottomwidget(), &BottomWidget::updateArrowColors);

    connect(colorWidget->colorSwatch("bottomcorner", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setFakeButtonDarkColor);
    connect(colorWidget->colorSwatch("bottomcorner", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setFakeButtonMainColor);
    connect(colorWidget->colorSwatch("bottomcorner", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setFakeButtonLightColor);
    connect(colorWidget->colorSwatch("bottomcorner", "iconmain"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setFakeButtonIconMainColor);
    connect(colorWidget->colorSwatch("bottomcorner", "iconlight"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget(), &BottomWidget::setFakeButtonIconLightColor);
    connect(colorWidget, &ColorWidget::bottomcornerColorChanged, _consoleWidget->bottomwidget(), &BottomWidget::updateFakeButtonColors);

    connect(colorWidget->colorSwatch("topcorner", "main"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setMainColor);
    connect(colorWidget->colorSwatch("topcorner", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setShadowColor);
    connect(colorWidget->colorSwatch("topcorner", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setTextMainColor);
    connect(colorWidget, &ColorWidget::topcornerColorChanged, _consoleWidget->topview(), &TopView::updateColors);

    connect(colorWidget->colorSwatch("folderview", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setIconDarkColor);
    connect(colorWidget->colorSwatch("folderview", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setMainColor);
    connect(colorWidget->colorSwatch("folderview", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setIconLightColor);
    connect(colorWidget->colorSwatch("folderview", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::setShadowColor);
    connect(colorWidget, &ColorWidget::folderviewColorChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::updateColors);

    connect(colorWidget->colorSwatch("gametext", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gametextwidget(), &GameTextWidget::setMainColor);
    connect(colorWidget->colorSwatch("gametext", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gametextwidget(), &GameTextWidget::setTextMainColor);
    connect(colorWidget, &ColorWidget::gametextColorChanged, _consoleWidget->bottomwidget()->gametextwidget(), &GameTextWidget::updateColors);

    connect(colorWidget->colorSwatch("demotext", "main"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setDemoMainColor);
    connect(colorWidget->colorSwatch("demotext", "textmain"), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setDemoTextMainColor);
    connect(colorWidget, &ColorWidget::demotextColorChanged, _consoleWidget->topview(), &TopView::updateDemoColors);

}

void KameWidget::connectTextureWidget(TextureWidget* textureWidget) {
    connect(textureWidget, &TextureWidget::topDrawTypeChanged, _consoleWidget, &ConsoleWidget::onTopDrawTypeChanged);
    connect(textureWidget->topColorSwatch(), &ColorSwatch::colorChanged, _consoleWidget->topview(), &TopView::setColor);
    connect(textureWidget, &TextureWidget::bottomDrawTypeChanged, _consoleWidget, &ConsoleWidget::onBottomDrawTypeChanged);

    connect(textureWidget->bottomColorSwatch("outer", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomview(), &BottomView::setDarkColor);
    connect(textureWidget->bottomColorSwatch("outer", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomview(), &BottomView::setMainColor);
    connect(textureWidget->bottomColorSwatch("inner", "main"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setMainColor);
    connect(textureWidget->bottomColorSwatch("inner", "shadow"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setShadowColor);
    connect(textureWidget->bottomColorSwatch("inner", "dark"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setIconDarkColor);
    connect(textureWidget->bottomColorSwatch("inner", "light"), &ColorSwatch::colorChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::setIconLightColor);

    connect(textureWidget, &TextureWidget::folderImageChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::onFolderTextureChanged);
    connect(textureWidget, &TextureWidget::fileImageChanged, _consoleWidget->bottomwidget()->gridwidget(), &GridWidget::onFileTextureChanged);
    connect(textureWidget, &TextureWidget::fileImageChanged, _consoleWidget->bottomwidget()->foldergrid(), &GridWidget::onFileTextureChanged);

    connect(this, &KameWidget::windowActive, textureWidget, &TextureWidget::onActive);
}

void KameWidget::connectAudioWidget(AudioWidget *audioWidget) {
    connect(_consoleWidget->bottomwidget()->gridwidget(), &GridWidget::playCursor, audioWidget->picker("cursor"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->foldergrid(), &GridWidget::playCursor, audioWidget->picker("cursor"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::playLaunch, audioWidget->picker("launch"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::playFolder, audioWidget->picker("folder"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->openclosewidget(), &OpenCloseWidget::playClose, audioWidget->picker("close"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->gridwidget(), &GridWidget::playFrame0, audioWidget->picker("frame0"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->gridwidget(), &GridWidget::playFrame1, audioWidget->picker("frame1"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->gridwidget(), &GridWidget::playFrame2, audioWidget->picker("frame2"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->foldergrid(), &GridWidget::playFrame0, audioWidget->picker("frame0"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->foldergrid(), &GridWidget::playFrame1, audioWidget->picker("frame1"), &AudioPicker::play);
    connect(_consoleWidget->bottomwidget()->foldergrid(), &GridWidget::playFrame2, audioWidget->picker("frame2"), &AudioPicker::play);
    connect(this, &KameWidget::windowActive, audioWidget, &AudioWidget::playResume);
    connect(this, &KameWidget::windowInactive, audioWidget, &AudioWidget::pauseAll);
}

void KameWidget::offerSmallerInterface(const QString &skin) {
    QSettings settings;
    QScrollArea *preview = findChild<QScrollArea*>("preview");
    // The skin chosen in the settings is shown at once but only saved with Save, so it is passed in.
    const bool skinChanged = !skin.isEmpty();
    const QString declined = "interface/declined/" + (skinChanged ? skin : settings.value("skin").toString());
    if (preview == nullptr || _consoleWidget == nullptr || screen() == nullptr) {
        return;
    }
    // How tall the window would have to be to show the whole console, and how tall it can be.
    const int missing = _consoleWidget->height() - preview->viewport()->height();
    if (missing <= 0) {
        return;
    }
    const int needed = height() + missing;
    const int room = screen()->availableGeometry().height() - (frameGeometry().height() - height());
    // A window that is not as tall as the screen allows grows first, as far as the console needs,
    // and moves up if it would reach past the bottom of the screen.
    if (!isMaximized() && !isFullScreen() && height() < room) {
        resize(width(), std::min(needed, room));
        const QRect area = screen()->availableGeometry();
        const QRect frame = frameGeometry();
        if (frame.bottom() > area.bottom()) {
            move(x(), std::max(area.top(), y() - (frame.bottom() - area.bottom())));
        }
    }
    // The offer comes once at start, and after a skin change unless declined for that skin.
    if (needed <= room || (skinChanged ? settings.value(declined).toBool() : settings.value("interface/asked").toBool())) {
        return;
    }
    const int current = settings.value("interface/scale", 100).toInt();
    const int scale = std::max(60, (current * room / needed) / 5 * 5);
    if (scale >= current) {
        return;
    }
    settings.setValue("interface/asked", true);
    QMessageBox box(QMessageBox::Question, tr("Interface Size"),
        tr("The console preview does not fit on this screen, so part of it is cut off. Make Kaiju's interface smaller (%1%) so that it fits?").arg(scale)
            + "\n\n" + tr("You can change this later under Settings, Interface size."),
        QMessageBox::NoButton, this);
    QPushButton *smaller = box.addButton(tr("Make Smaller and Restart"), QMessageBox::AcceptRole);
    box.addButton(tr("Keep This Size"), QMessageBox::RejectRole);
    box.exec();
    if (box.clickedButton() != smaller) {
        // Not asked again for this skin; another skin that does not fit still asks.
        settings.setValue(declined, true);
        return;
    }
    settings.setValue("interface/scale", scale);
    settings.sync();
    if (_consoleWidget->checkQuit()) {
        restart();
    }
}

void KameWidget::restart() {
    saveWindowState();
    const QStringList arguments = QCoreApplication::arguments().mid(1);
#ifdef Q_OS_MACOS
    // The app is opened through its bundle once this copy has quit, so the Dock shows one icon.
    const QString bundle = Updater::bundlePath();
    if (!bundle.isEmpty()) {
        QProcess::startDetached("/bin/sh", {"-c", "while kill -0 \"$0\" 2>/dev/null; do sleep 0.2; done; exec /usr/bin/open \"$1\"",
                                            QString::number(QCoreApplication::applicationPid()), bundle});
        QCoreApplication::quit();
        return;
    }
#endif
    QProcess::startDetached(QCoreApplication::applicationFilePath(), arguments);
    QCoreApplication::quit();
}

void KameWidget::checkForUpdates(bool quiet) {
    if (_updater == nullptr) {
        _updater = new Updater(this);
    }
    _updater->check(quiet);
}

ConsoleWidget *KameWidget::consolewidget() {
    return _consoleWidget;
}

void KameWidget::mousePressEvent(QMouseEvent *event) {
    // Kame Editor's window has no frame: it is moved by dragging the console.
    if (_docked && event->button() == Qt::LeftButton && windowHandle() != nullptr) {
        windowHandle()->startSystemMove();
        event->accept();
        return;
    }
    QMainWindow::mousePressEvent(event);
}

void KameWidget::paintEvent(QPaintEvent *event) {
    if (!_docked) {
        QMainWindow::paintEvent(event);
        return;
    }
    // As in Kame Editor: a dimmed backdrop with dashed outlines marking where panels can dock.
    QPainter p(this);
    QPen pen;
    pen.setColor(Color::MAIN);
    pen.setDashPattern(QVector<qreal>() << 4 << 2);
    p.setPen(pen);
    p.setBrush(Qt::transparent);
    QColor color = Color::BLACK;
    color.setAlpha(0xC0);
    p.fillRect(0, 0, width() - 1, height() - 1, color);
    p.drawRect(0, 0, width() - 1, height() - 1);
    color = Color::MAIN;
    color.setAlpha(0xF0);
    pen.setColor(color);
    pen.setDashPattern(QVector<qreal>() << 1 << 3);
    p.setPen(pen);
    p.drawRect(80, 80, width() - 1 - 160, height() - 1 - 160);
}

void KameWidget::closeEvent(QCloseEvent *event) {
    if (_consoleWidget != nullptr && _consoleWidget->checkQuit()) {
        saveWindowState();
        event->accept();
    } else {
        event->ignore();
    }
}
