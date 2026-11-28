// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>

#include "previewpanel.h"
#include "../color.h"
#include "../consolewidget.h"
#include "../dock/audiopicker.h"
#include "../appearance.h"

static bool isImage(const QString &path) {
    static const QStringList suffixes = {"png", "jpg", "jpeg", "bmp", "gif", "webp"};
    return suffixes.contains(QFileInfo(path).suffix().toLower());
}

// A little drawing of the part of the console a slot belongs to.
static QPixmap symbolPicture(DropTile::Symbol symbol) {
    QPixmap picture(88, 56);
    picture.fill(Qt::transparent);
    QPainter p(&picture);
    p.setRenderHint(QPainter::Antialiasing);
    const QPen outline(Color::MUTED, 3);
    const QColor marked(Color::MAIN);
    auto box = [&](const QRect &rect, bool filled) {
        p.setPen(outline);
        p.setBrush(filled ? QBrush(marked) : QBrush(Qt::NoBrush));
        p.drawRoundedRect(rect, 3, 3);
    };
    QFont font = p.font();
    font.setPixelSize(28);
    font.setBold(true);
    p.setFont(font);
    switch (symbol) {
        case DropTile::TOP:
        case DropTile::BOTTOM:
        case DropTile::BOTH:
            box(QRect(20, 4, 48, 22), symbol != DropTile::BOTTOM);
            box(QRect(27, 30, 34, 22), symbol != DropTile::TOP);
            break;
        case DropTile::LARGE_ICON:
        case DropTile::SMALL_ICON: {
            const bool large = symbol == DropTile::LARGE_ICON;
            const QRect rect = large ? QRect(20, 4, 48, 48) : QRect(28, 12, 32, 32);
            box(rect, false);
            font.setPixelSize(large ? 28 : 20);
            p.setFont(font);
            p.setPen(marked);
            p.drawText(rect, Qt::AlignCenter, large ? "L" : "S");
            break;
        }
        case DropTile::FOLDER:
        case DropTile::OPEN_FOLDER:
            box(QRect(18, 10, 24, 12), false);
            box(QRect(18, 18, 52, 32), symbol == DropTile::FOLDER);
            if (symbol == DropTile::OPEN_FOLDER) {
                p.setBrush(marked);
                p.drawPolygon(QPolygon() << QPoint(26, 30) << QPoint(80, 30) << QPoint(70, 50) << QPoint(18, 50));
            }
            break;
    }
    return picture;
}

DropTile::DropTile(Symbol symbol, const QString &label, std::function<QString()> current, std::function<void(const QString &)> use)
        : _current(current), _use(use), _symbol(symbol) {
    setAccessibleName(label);
    setToolButtonStyle(Qt::ToolButtonIconOnly);
    setIconSize(QSize(44, 28));
    setAcceptDrops(true);
    setCursor(Qt::PointingHandCursor);
    setToolTip(label + "\n" + tr("Click to choose an image, or drop one here."));
    connect(this, &QToolButton::clicked, this, [this, label]() {
        const QString path = QFileDialog::getOpenFileName(window(), label, QString(),
            tr("Images (*.png *.jpg *.jpeg *.gif *.bmp *.webp)"));
        if (!path.isEmpty()) {
            _use(path);
        }
    });
    // The drawings use the interface colors, so they are made again when those change.
    Appearance::follow(this, [this]() {
        _shown = "-";
        refresh();
    });
}

void DropTile::refresh() {
    const QString path = _current();
    const QString state = path + QString::number(QFileInfo(path).lastModified().toMSecsSinceEpoch());
    if (state == _shown) {
        return;
    }
    _shown = state;
    QPixmap picture(path);
    if (picture.isNull()) {
        picture = symbolPicture(_symbol);
    }
    setIcon(QIcon(picture.scaled(iconSize() * 2, Qt::KeepAspectRatio, Qt::SmoothTransformation)));
}

void DropTile::dragEnterEvent(QDragEnterEvent *event) {
    const QList<QUrl> urls = event->mimeData()->urls();
    if (!urls.isEmpty() && urls.first().isLocalFile() && isImage(urls.first().toLocalFile())) {
        event->acceptProposedAction();
    }
}

void DropTile::dropEvent(QDropEvent *event) {
    const QString path = event->mimeData()->urls().first().toLocalFile();
    event->acceptProposedAction();
    // Return from the drop handler first: applying may open a dialog.
    QTimer::singleShot(0, this, [this, path]() { _use(path); });
}

PreviewPanel::PreviewPanel(QWidget *preview, ConsoleWidget *console, AudioPicker *music, QAction *mute, QAction *lid) {
    setObjectName("previewPanel");
    setAttribute(Qt::WA_StyledBackground);

    _tiles = new QHBoxLayout();
    _tiles->addStretch();
    _tiles->addStretch();

    auto button = [](const QString &text, const QString &tip, bool checkable) {
        QToolButton *b = new QToolButton();
        b->setText(text);
        b->setToolTip(tip);
        b->setCheckable(checkable);
        b->setCursor(Qt::PointingHandCursor);
        return b;
    };

    // The same switch as the joystick on the console.
    QToolButton *animate = button(tr("Animate"), tr("Play/Pause Animations"), true);
    QAbstractButton *joystick = console->animationButton();
    animate->setChecked(joystick->isChecked());
    connect(animate, &QToolButton::toggled, joystick, &QAbstractButton::setChecked);
    connect(joystick, &QAbstractButton::toggled, animate, &QToolButton::setChecked);

    QToolButton *folder = button(tr("Folder"), tr("Show the inside of a folder"), true);
    BottomWidget *bottom = console->bottomwidget();
    connect(folder, &QToolButton::clicked, bottom, [bottom](bool open) {
        if (open) {
            bottom->onFolderOpen();
        } else {
            bottom->folderbackbutton()->click();
        }
    });
    connect(bottom, &BottomWidget::folderStateChanged, folder, &QToolButton::setChecked);

    QToolButton *silence = new QToolButton();
    silence->setDefaultAction(mute);
    silence->setCursor(Qt::PointingHandCursor);
    QToolButton *open = new QToolButton();
    open->setDefaultAction(lid);
    open->setCursor(Qt::PointingHandCursor);

    QToolButton *load = button(tr("Load..."), tr("Choose the background music"), false);
    connect(load, &QToolButton::clicked, music, &AudioPicker::onSelectClicked);
    QToolButton *play = button(tr("Play"), tr("Play the background music"), false);
    connect(play, &QToolButton::clicked, music, &AudioPicker::play);
    QToolButton *stop = button(tr("Stop"), tr("Stop the background music"), false);
    connect(stop, &QToolButton::clicked, music, &AudioPicker::stop);
    QSlider *volume = new QSlider(Qt::Horizontal);
    volume->setRange(0, 100);
    volume->setFixedWidth(90);
    volume->setToolTip(tr("Music volume in this preview"));
    volume->setValue(QSettings().value("preview/volume", 100).toInt());
    music->setVolume(volume->value());
    connect(volume, &QSlider::valueChanged, music, [music](int value) {
        music->setVolume(value);
        QSettings().setValue("preview/volume", value);
    });

    QHBoxLayout *switches = new QHBoxLayout();
    switches->addStretch();
    switches->addWidget(animate);
    switches->addWidget(folder);
    switches->addWidget(silence);
    switches->addWidget(open);
    switches->addSpacing(18);
    switches->addWidget(new QLabel(tr("Music")));
    switches->addWidget(load);
    switches->addWidget(play);
    switches->addWidget(stop);
    switches->addWidget(volume);
    switches->addStretch();

    // Both rows stay slim, so the console still fits a small laptop screen.
    _tiles->setSpacing(4);
    switches->setSpacing(4);
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(4, 3, 4, 3);
    layout->setSpacing(2);
    layout->addLayout(_tiles);
    layout->addWidget(preview, 1);
    layout->addLayout(switches);
}

void PreviewPanel::addTile(DropTile *tile) {
    _tiles->insertWidget(_tiles->count() - 1, tile);
    _slots << tile;
}

void PreviewPanel::refresh() {
    for (DropTile *tile : _slots) {
        tile->refresh();
    }
}
