// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <algorithm>

#include "colortools.h"
#include "autocolors.h"
#include "../kamewidget.h"
#include "../sourcefile.h"
#include "../dock/kameaccordion/kameaccordion.h"

static const int PALETTE_SIZE = 20;

// The theme maps behind one color group, with the prefix used on the clipboard.
static QList<QPair<QString, QMap<QString, QColor>*>> colorMaps(const QString &key) {
    static const QMap<QString, QMap<QString, QColor>*> plain = {
        {"cursor", &SourceFile::cursorcolors}, {"folder", &SourceFile::foldercolors}, {"file", &SourceFile::filecolors},
        {"arrowbuttonbase", &SourceFile::arrowbuttonbasecolors}, {"arrowbuttonarrow", &SourceFile::arrowbuttonarrowcolors},
        {"bottomcorner", &SourceFile::bottomcornercolors}, {"topcorner", &SourceFile::topcornercolors},
        {"folderview", &SourceFile::folderviewcolors}, {"gametext", &SourceFile::gametextcolors}, {"demotext", &SourceFile::demotextcolors}};
    QList<QPair<QString, QMap<QString, QColor>*>> result;
    if (plain.contains(key)) {
        result << qMakePair(QString(), plain[key]);
    }
    return result;
}

static QList<QPair<QString, QMap<QString, QVariant>*>> variantMaps(const QString &key) {
    QList<QPair<QString, QMap<QString, QVariant>*>> result;
    if (key == "openclose") {
        result << qMakePair(QString("open."), &SourceFile::opencolors) << qMakePair(QString("close."), &SourceFile::closecolors);
    } else if (key == "folderbackbutton") {
        result << qMakePair(QString(), &SourceFile::folderbackbuttoncolors);
    }
    return result;
}

static bool *enabledFlag(const QString &key) {
    static const QMap<QString, bool*> flags = {
        {"cursor", &SourceFile::cursorcolorEnabled}, {"folder", &SourceFile::foldercolorEnabled}, {"file", &SourceFile::filecolorEnabled},
        {"openclose", &SourceFile::openclosecolorEnabled}, {"folderbackbutton", &SourceFile::folderbackbuttoncolorEnabled},
        {"arrowbuttonbase", &SourceFile::arrowbuttonbasecolorEnabled}, {"arrowbuttonarrow", &SourceFile::arrowbuttonarrowcolorEnabled},
        {"bottomcorner", &SourceFile::bottomcornercolorEnabled}, {"topcorner", &SourceFile::topcornercolorEnabled},
        {"folderview", &SourceFile::folderviewcolorEnabled}, {"gametext", &SourceFile::gametextcolorEnabled},
        {"demotext", &SourceFile::demotextcolorEnabled}};
    return flags.value(key, nullptr);
}

ColorTools::ColorTools(KameWidget *window, ColorWidget *colors) : _window(window), _colors(colors) {
    QLineEdit *search = new QLineEdit();
    search->setPlaceholderText(tr("Filter color groups..."));
    search->setClearButtonEnabled(true);
    connect(search, &QLineEdit::textChanged, this, &ColorTools::filter);
    QAction *clear = new QAction(search);
    clear->setShortcut(Qt::Key_Escape);
    clear->setShortcutContext(Qt::WidgetShortcut);
    connect(clear, &QAction::triggered, search, &QLineEdit::clear);
    search->addAction(clear);

    QPushButton *automatic = new QPushButton(tr("Auto Colors..."));
    connect(automatic, &QPushButton::clicked, this, [this]() { AutoColors::run(_window); });

    QHBoxLayout *top = new QHBoxLayout();
    top->addWidget(search, 1);
    top->addWidget(automatic);

    QGridLayout *grid = new QGridLayout();
    grid->setSpacing(3);
    for (int i = 0; i < PALETTE_SIZE; i++) {
        QPushButton *swatch = new QPushButton();
        swatch->setFixedHeight(18);
        swatch->setCursor(Qt::PointingHandCursor);
        swatch->hide();
        connect(swatch, &QPushButton::clicked, this, [this, swatch]() {
            QString name = swatch->property("color").toString();
            QGuiApplication::clipboard()->setText(name);
            _window->statusBar()->showMessage(tr("Copied %1: paste it into the color picker's hex field.").arg(name), 5000);
        });
        grid->addWidget(swatch, i / 10, i % 10);
        _palette << swatch;
    }

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->addLayout(top);
    _paletteTitle = new QLabel(tr("Add a wallpaper to see its color palette here."));
    _paletteTitle->setWordWrap(true);
    layout->addWidget(_paletteTitle);
    layout->addLayout(grid);

    // Wallpapers can change while this page is open.
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [this]() {
        if (isVisible()) {
            refreshPalette();
        }
    });
    timer->start(1000);

    KameAccordion *accordion = _colors->contents();
    for (int i = 0; i < accordion->numberOfContentPanes(); i++) {
        ClickableFrame *header = accordion->getContentPane(i)->clickableFrame();
        QString key = header->loadIcon()->objectName();
        if (key.isEmpty()) {
            continue;
        }
        connect(accordion->getContentPane(i), &ContentPane::visibilityToggled, this, [this, key](bool enabled) {
            if (enabled) {
                QTimer::singleShot(0, this, [this, key]() { fillUnset(key); });
            }
        });
        header->setContextMenuPolicy(Qt::CustomContextMenu);
        connect(header, &QWidget::customContextMenuRequested, this, [this, key, header](const QPoint &point) {
            groupMenu(key, header->mapToGlobal(point));
        });
    }
}

void ColorTools::showEvent(QShowEvent *event) {
    QWidget::showEvent(event);
    refreshPalette();
}

void ColorTools::filter(const QString &text) {
    KameAccordion *accordion = _colors->contents();
    for (int i = 0; i < accordion->numberOfContentPanes(); i++) {
        ContentPane *pane = accordion->getContentPane(i);
        bool match = text.isEmpty() || pane->getHeader().contains(text, Qt::CaseInsensitive);
        const QList<QLabel*> labels = pane->getContentFrame()->findChildren<QLabel*>();
        for (QLabel *label : labels) {
            match = match || label->text().contains(text, Qt::CaseInsensitive);
        }
        pane->setVisible(match);
    }
}

// The most used colors of the wallpapers.
void ColorTools::refreshPalette() {
    QStringList images;
    images << SourceFile::toptexture << SourceFile::bottomtexture;
    QString source = images.join("|");
    if (source == _paletteSource) {
        return;
    }
    _paletteSource = source;
    QHash<QRgb, int> counts;
    for (const QString &path : images) {
        QImage image = path.isEmpty() ? QImage() : QImage(path);
        if (image.isNull()) {
            continue;
        }
        image = image.scaled(128, 64).convertToFormat(QImage::Format_ARGB32);
        for (int y = 0; y < image.height(); y++) {
            for (int x = 0; x < image.width(); x++) {
                QRgb p = image.pixel(x, y);
                if (qAlpha(p) > 128) {
                    counts[qRgb(qRed(p) & 0xe0, qGreen(p) & 0xe0, qBlue(p) & 0xe0)]++;
                }
            }
        }
    }
    QList<QRgb> keys = counts.keys();
    std::sort(keys.begin(), keys.end(), [&counts](QRgb a, QRgb b) { return counts[a] > counts[b]; });
    _paletteTitle->setText(keys.isEmpty() ? tr("Add a wallpaper to see its color palette here.") : tr("Image palette (click a color to copy it)"));
    for (int i = 0; i < PALETTE_SIZE; i++) {
        _palette[i]->setVisible(i < keys.size());
        if (i < keys.size()) {
            // Centre of the bucket
            QString name = QColor(qRed(keys[i]) | 0x10, qGreen(keys[i]) | 0x10, qBlue(keys[i]) | 0x10).name();
            _palette[i]->setProperty("color", name);
            _palette[i]->setToolTip(name);
            _palette[i]->setStyleSheet("background: " + name + "; border: 1px solid #555; border-radius: 3px; padding: 0;");
        }
    }
}

void ColorTools::groupMenu(const QString &key, const QPoint &position) {
    QMenu menu(this);
    QAction *copy = menu.addAction(tr("Copy All Colors"));
    QAction *paste = menu.addAction(tr("Paste Colors"));
    paste->setEnabled(QGuiApplication::clipboard()->text().contains("kaiju-colors"));
    QAction *chosen = menu.exec(position);
    if (chosen == copy) {
        copyGroup(key);
    } else if (chosen == paste) {
        pasteGroup(key);
    }
}

void ColorTools::copyGroup(const QString &key) {
    QJsonObject colors;
    for (const auto &entry : colorMaps(key)) {
        for (auto it = entry.second->cbegin(); it != entry.second->cend(); ++it) {
            if (it.value().isValid()) {
                colors[entry.first + it.key()] = it.value().name(QColor::HexArgb);
            }
        }
    }
    for (const auto &entry : variantMaps(key)) {
        for (auto it = entry.second->cbegin(); it != entry.second->cend(); ++it) {
            QColor color = it.value().value<QColor>();
            if (it.key() != "textshadowpos" && color.isValid()) {
                colors[entry.first + it.key()] = color.name(QColor::HexArgb);
            }
        }
    }
    if (colors.isEmpty()) {
        _window->statusBar()->showMessage(tr("This group has no colors set yet."), 4000);
        return;
    }
    QJsonObject document;
    document["kaiju-colors"] = colors;
    QGuiApplication::clipboard()->setText(QString::fromUtf8(QJsonDocument(document).toJson()));
}

void ColorTools::fillUnset(const QString &key) {
    for (const auto &entry : colorMaps(key)) {
        for (const QColor &color : std::as_const(*entry.second)) {
            if (color.isValid()) {
                return;
            }
        }
    }
    for (const auto &entry : variantMaps(key)) {
        for (auto it = entry.second->cbegin(); it != entry.second->cend(); ++it) {
            if (it.key() != "textshadowpos" && it.value().value<QColor>().isValid()) {
                return;
            }
        }
    }
    _window->applyEdit([&key]() {
        // Take just this group from a full set of automatic colors.
        QByteArray before = SourceFile::snapshot();
        AutoColors::generate(AutoColors::LIGHT);
        QList<QMap<QString, QColor>> plain;
        QList<QMap<QString, QVariant>> mixed;
        for (const auto &entry : colorMaps(key)) {
            plain << *entry.second;
        }
        for (const auto &entry : variantMaps(key)) {
            mixed << *entry.second;
        }
        SourceFile::restore(before);
        int i = 0;
        for (const auto &entry : colorMaps(key)) {
            *entry.second = plain[i++];
        }
        i = 0;
        for (const auto &entry : variantMaps(key)) {
            *entry.second = mixed[i++];
        }
        if (enabledFlag(key) != nullptr) {
            *enabledFlag(key) = true;
        }
    });
}

void ColorTools::pasteGroup(const QString &key) {
    QJsonObject colors = QJsonDocument::fromJson(QGuiApplication::clipboard()->text().toUtf8()).object()["kaiju-colors"].toObject();
    int applied = 0;
    _window->applyEdit([&]() {
        // Match by "open.main" first, then plain "main", so schemes move between different groups.
        auto find = [&colors](const QString &prefix, const QString &name) {
            for (const QString &candidate : {prefix + name, name, "open." + name}) {
                QColor color(colors.value(candidate).toString());
                if (color.isValid()) {
                    return color;
                }
            }
            return QColor();
        };
        for (const auto &entry : colorMaps(key)) {
            for (const QString &name : entry.second->keys()) {
                QColor color = find(entry.first, name);
                if (color.isValid()) {
                    (*entry.second)[name] = color;
                    applied++;
                }
            }
        }
        for (const auto &entry : variantMaps(key)) {
            for (const QString &name : entry.second->keys()) {
                QColor color = find(entry.first, name);
                if (name != "textshadowpos" && color.isValid()) {
                    (*entry.second)[name] = color;
                    applied++;
                }
            }
        }
        if (applied > 0 && enabledFlag(key) != nullptr) {
            *enabledFlag(key) = true;
        }
    });
    _window->statusBar()->showMessage(tr("Pasted %n color(s).", "", applied), 4000);
}
