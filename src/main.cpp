// This file is part of Kame Editor.
// Copyright (C) 2019 beelzy
// 
// Kame Editor is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// Kame Editor is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
// 
// You should have received a copy of the GNU General Public License
// along with Kame Editor.  If not, see <https://www.gnu.org/licenses/>.

#include <QApplication>
#include <QTemporaryDir>
#include <QStyleHints>
#include <QPainter>
#include <QImage>
#include <QTranslator>
#include <QLibraryInfo>
#include <QTimer>
#include <QFile>
#include <QFileInfo>

#include "kamewidget.h"
#include "color.h"

// Dropdown lists are only as wide as their box, which cuts off long entries next to the
// check mark. Widen each list to fit as it opens.
class PopupFitter : public QObject {
    protected:
        bool eventFilter(QObject *object, QEvent *event) override {
            if (event->type() == QEvent::Show && object->inherits("QComboBoxPrivateContainer")) {
                QWidget *popup = static_cast<QWidget*>(object);
                if (QComboBox *box = qobject_cast<QComboBox*>(popup->parentWidget())) {
                    int widest = 0;
                    for (int i = 0; i < box->count(); i++) {
                        int icon = box->itemIcon(i).isNull() ? 0 : box->iconSize().width() + 4;
                        widest = qMax(widest, box->view()->fontMetrics().horizontalAdvance(box->itemText(i)) + icon);
                    }
                    // Room for the check mark, margins and a scroll bar.
                    int width = widest + 64;
                    if (width > popup->width()) {
                        QRect area = popup->geometry();
                        area.setWidth(width);
                        if (QScreen *screen = box->screen()) {
                            area.moveLeft(qMax(screen->availableGeometry().left(), qMin(area.left(), screen->availableGeometry().right() - width)));
                        }
                        popup->setGeometry(area);
                    }
                }
            }
            return QObject::eventFilter(object, event);
        }
};

int main(int argc, char *argv[]) {
#ifdef Q_OS_LINUX
    // OpenGL fails to start under Wayland on some systems, so X11 is tried first where it exists.
    if (!qEnvironmentVariableIsSet("QT_QPA_PLATFORM") && qEnvironmentVariableIsSet("WAYLAND_DISPLAY")
            && qEnvironmentVariableIsSet("DISPLAY")) {
        qputenv("QT_QPA_PLATFORM", "xcb;wayland");
    }
#endif
    // Unfortunately, it appears Mesa or Intel integrated graphics or some combination of the two haven't been playing nicely with OpenGL multisampling since Qt 5.12, so we make it possible to disable msaa by running it with an extra argument.
    bool msaa = true;
    for (int i = 0; i < argc; i++) {
        if (QString(argv[i]) == "--no-msaa") {
            msaa = false;
        }
    }
    QSurfaceFormat fmt;
    fmt.setDepthBufferSize(24);

    fmt.setSwapInterval(1);
    if (msaa) {
        fmt.setSamples(8);
    }
    fmt.setVersion(3, 3);
    fmt.setProfile(QSurfaceFormat::CoreProfile);
    fmt.setAlphaBufferSize(8);
    QSurfaceFormat::setDefaultFormat(fmt);


    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication a(argc, argv);
    QCoreApplication::setApplicationName("kaiju-editor");
    QCoreApplication::setOrganizationName("kaiju-editor");

    QString locale = QLocale::system().name();
    QSettings settings;
    if (!settings.contains("skin")) {
        settings.setValue("skin", "new3dsxl");
    }
    if (settings.contains("locale")) {
        locale = settings.value("locale").toString();
    }

    const QString appearance = settings.value("appearance", "dark").toString();
    const bool light = appearance == "light"
        || (appearance == "auto" && QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Light);
    Color::load(light, QColor(settings.value("accent").toString()));
    // Checkboxes, sliders and title bars are drawn by the system, so tell it which look to use.
    if (appearance != "auto") {
        QGuiApplication::styleHints()->setColorScheme(light ? Qt::ColorScheme::Light : Qt::ColorScheme::Dark);
    }
    settings.setValue("currentAppearance", appearance);
    settings.setValue("currentAccent", settings.value("accent").toString());

    QTranslator translator;
    translator.load("kameeditor_" + locale, ":/translations/");
    a.installTranslator(&translator);

    QTranslator baseTranslator;
    baseTranslator.load("qtbase_" + locale, ":/translations/");
    a.installTranslator(&baseTranslator);

    qputenv("PATH", qgetenv("PATH") + ":" + QCoreApplication::applicationDirPath().toLocal8Bit());

#ifndef Q_OS_MACOS
    // On macOS the Dock uses the bundle icon, which has the margin the system expects.
    QIcon appIcon;
    appIcon.addFile(":/resources/icons/icon-64x64.png");
    appIcon.addFile(":/resources/icons/icon-256x256.png");
    a.setWindowIcon(appIcon);
#endif

    // The arrow pictures are green; for any other accent they are repainted into a temporary folder.
    QTemporaryDir arrows;
    auto arrow = [&arrows](const QString &name) {
        const QString original = ":/resources/dock/" + name + ".png";
        if (Color::MAIN == Color::DEFAULT_ACCENT || !arrows.isValid()) {
            return original;
        }
        QImage picture = QImage(original).convertToFormat(QImage::Format_ARGB32_Premultiplied);
        QPainter painter(&picture);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(picture.rect(), Color::MAIN);
        painter.end();
        const QString path = arrows.filePath(name + ".png");
        return picture.save(path) ? path : original;
    };

    QPalette pal = QPalette();
    pal.setColor(QPalette::Window, Color::DARK);
    pal.setColor(QPalette::Light, Color::DARK);
    pal.setColor(QPalette::WindowText, Color::MAIN);
    pal.setColor(QPalette::Base, Color::BLACK);
    pal.setColor(QPalette::Text, Color::STRONG);
    // Most likely not needed, breaks on < Qt 5.12.
    //pal.setColor(QPalette::PlaceholderText, Color::MAIN);
    pal.setColor(QPalette::Button, Color::DARK);
    pal.setColor(QPalette::ButtonText, Color::MAIN);
    pal.setColor(QPalette::BrightText, Color::STRONG);
    pal.setColor(QPalette::Highlight, Color::MAIN);
    pal.setColor(QPalette::Link, Color::MAIN);
    pal.setColor(QPalette::HighlightedText, Color::LIGHT);

    a.setPalette(pal);

    QFont font = QFont("Nimbus Sans");
    font.setPixelSize(13);
    a.setFont(font);

    QString styles = "QScrollArea {background-color: transparent;}"
            "QScrollArea > QWidget > QWidget {background-color: transparent;}"
            "QScrollArea > QWidget > QScrollBar {background-color: " + Color::BLACK.name() + ";}"
            "QScrollBar {background: " + Color::BLACK.name() + "; border-radius: 7px;}"
            "QScrollBar:vertical {margin: 14px 0 14px 0; width: 15px;}"
            "QScrollBar:horizontal {margin: 0 14px 0 14px; height: 15px;}"
            "QScrollBar::handle {background: " + Color::DARK.name() + "; border: 1px solid " + Color::MAIN.name() + "; border-radius: 7px;}"
            "QScrollBar::handle:vertical {min-height: 32px;}"
            "QScrollBar::handle:horizontal {min-width: 32px;}"
            "QScrollBar::add-line, QScrollBar::sub-line {background: " + Color::DARK.name() + "; border-radius: 7px; border: 1px solid " + Color::MAIN.name() + ";}"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {height: 14px;}"
            "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {width: 14px;}"
            "QScrollBar::add-line:vertical {subcontrol-position: bottom; subcontrol-origin: margin;}"
            "QScrollBar::sub-line:vertical {subcontrol-position: top; subcontrol-origin: margin;}"
            "QScrollBar::add-line:horizontal {subcontrol-position: right; subcontrol-origin: margin;}"
            "QScrollBar::sub-line:horizontal {subcontrol-position: left; subcontrol-origin: margin;}"
            "QScrollBar::left-arrow, QScrollBar::right-arrow, QScrollBar::up-arrow, QScrollBar::down-arrow {background: transparent; width: 5px; height: 5px;}"
            "QScrollBar::down-arrow {image: url(" + arrow("arrowdown") + ");}"
            "QScrollBar::up-arrow {image: url(" + arrow("arrowup") + ");}"
            "QScrollBar::left-arrow {image: url(" + arrow("arrowleft") + ");}"
            "QScrollBar::right-arrow {image: url(" + arrow("arrowright") + ");}"
            "QComboBox {color: " + Color::MAIN.name() + "; border: 1px solid " + Color::MAIN.name() + "; border-radius: 3px; background-color: " + Color::DARK.name() + "; padding: 1px 3px; selection-background-color: " + Color::MAIN.name() + "; selection-color: " + Color::LIGHT.name() + ";}"
            "QComboBox::down-arrow {image: url(" + arrow("arrowdown") + ");}"
            "QComboBox::drop-down:button {border-left: 1px solid " + Color::MAIN.name() + "; outline: none;}"
            "QComboBox QAbstractItemView {border: 1px solid " + Color::MAIN.name() + "; background-color: " + Color::DARK.name() + "; outline: none;}"
            "KameAccordion {outline: none; border: none;}"
            "ClickableFrame {background: " + Color::MAIN.name() + "; outline: none; border: none;}"
            "ClickableFrame QLabel {color: " + Color::LIGHT.name() + ";}"
            "EditorPage ClickableFrame QPushButton {border: none; outline: none; margin: 0; padding: 0;}"
            "AudioPicker ClickableFrame {background: none;}"
            "AudioPicker ClickableFrame QLabel {color: " + Color::MAIN.name() + ";}"
            "AudioPicker ContentPane .QFrame {background-color: " + Color::BLACK.name() + ";}"
            "QFrame, ContentPane {outline: none; border: none;}"
            "ClickableFrame:hover {background-color: " + Color::HOVER_HEADER.name() + ";}"
            "QTabBar::tab {background-color: " + Color::DARK.name() + "; border: 1px solid " + Color::MAIN.name() + "; border-bottom: " + Color::DARK.name() + "; outline: none; padding: 5px 10px; border-top-left-radius: 6px; border-top-right-radius: 6px;}"
            "QTabBar::tab:hover {border: 1px solid " + Color::STRONG.name() + "; border-bottom: " + Color::DARK.name() + "; color: " + Color::STRONG.name() + ";}"
            "QTabBar::tab:selected {background-color: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + "; border: 1px solid " + Color::MAIN.name() + ";}"
            "QTabBar::tab:!selected {margin-top: 3px;}"
            "KameSlider > QSlider::groove {border: none; background: transparent; height: 2px; color: " + Color::MAIN.name() + ";}"
            "KameSlider > QSlider::sub-page, KameSlider > QSlider::add-page {"
            "margin-left: 7px; margin-right: 7px; background: " + Color::MAIN.name() + "; height: 3px;"
            "}"
            "KameSlider > QSlider::handle {background: " + Color::DARK.name() + "; margin-top: -7px; margin-bottom: -7px; width: 14px; height: 16px; border-radius: 8px; border: 1px solid " + Color::MAIN.name() + ";}"
            "KameSlider > QSlider::handle:hover {border: 1px solid " + Color::STRONG.name() + ";}"
            "ConsoleMenu > QPushButton {border: none; outline: none;}"
            "QLineEdit, QDoubleSpinBox, QSpinBox {color: " + Color::MAIN.name() + "; selection-background-color: " + Color::MAIN.name() + ";}"
            "QLineEdit:focus, QDoubleSpinBox:focus, QSpinBox:focus {border: 1px solid " + Color::MAIN.name() + "; border-radius: 3px;}"
            "QDoubleSpinBox::up-button, QSpinBox::up-button, QDoubleSpinBox::down-button, QSpinBox::down-button {background: " + Color::DARK.name() + "; outline: none;  border: none; border-image: none;}"
            "QDoubleSpinBox::up-button, QSpinBox::up-button {margin-top: -1px;}"
            "QDoubleSpinBox::down-button, QSpinBox::down-button {margin-bottom: -1px;}"
            "QDoubleSpinBox::up-button:disabled, QSpinBox::up-button:disabled, QDoubleSpinBox::up-button:off, QSpinBox::up-button:off, QDoubleSpinBox::down-button:disabled, QSpinBox::down-button:disabled, QDoubleSpinBox::down-button:off, QSpinBox::down-button:off {background: " + Color::PRESSED.name() + ";}"
            "QDoubleSpinBox::up-button:pressed, QSpinBox::up-button:pressed, QDoubleSpinBox::down-button:pressed, QSpinBox::down-button:pressed {background: " + Color::PRESSED.name() + ";}"
            "QDoubleSpinBox::up-arrow, QSpinBox::up-arrow {image: url(" + arrow("arrowup") + ");}"
            "QDoubleSpinBox::down-arrow, QSpinBox::down-arrow {image: url(" + arrow("arrowdown") + ");}"
            "QSpinBox:disabled {background: " + Color::DARK.name() + "; color: " + Color::FADED_BORDER.name() + ";}"
            "QCheckBox {color: " + Color::MAIN.name() + ";}"
            "QListView::item {color: " + Color::MAIN.name() + "; padding: 3px 0 3px 0;}"
            "QListView::item:active {color: " + Color::MAIN.name() + "; background: " + Color::BLACK.name() + ";}"
            "QListView::item:selected, QListView::item:selected:active, QListView::item:selected:alternate {background: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "QListView::item:alternate {background: " + Color::ALTERNATE.name() + ";}"
            "QListView::item:disabled, QListView::item:disabled:alternate {background: " + Color::DARK.name() + "; color: " + Color::FADED_BORDER.name() + ";}"
            "QTableView::item {color: " + Color::MAIN.name() + "; padding: 3px 0 3px 0;}"
            "QTableView::item:active {color: " + Color::MAIN.name() + "; background: " + Color::BLACK.name() + ";}"
            "QTableView::item:selected, QTableView::item:selected:active, QTableView::item:selected:alternate {background: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "QTableView::item:alternate {background: " + Color::ALTERNATE.name() + ";}"
            "QTableView::item:disabled, QtableView::item:disabled:alternate {background: " + Color::DARK.name() + "; color: " + Color::FADED_BORDER.name() + ";}"
            "QTableView#readonly::item:disabled {color: " + Color::MAIN.name() + "; background: " + Color::BLACK.name() + ";}"
            "QTableView#readonly::item:disabled:alternate {background: " + Color::ALTERNATE.name() + ";}"
            "QTableView::focus {border: none;}"
            "QTableView QHeaderView::section {background: " + Color::DARK.name() + "; padding-top: 3px; bottom: 3px; border: 1px solid " + Color::MAIN.name() + ";}"
            "QDialog QWidget {selection-background-color: " + Color::MAIN.name() + ";}"
            "QDialog QLineEdit, QDialog QPlainTextEdit {background: " + Color::BLACK.name() + "; border: 1px solid " + Color::BORDER.name() + "; border-radius: 3px; padding: 3px 4px;}"
            "QDialog QLineEdit:focus, QDialog QPlainTextEdit:focus {border-color: " + Color::MAIN.name() + ";}"
            "QTabWidget::pane {border: 1px solid " + Color::BORDER.name() + "; border-radius: 4px; top: -1px;}"
            "EditorPage QPushButton, ColorTools QPushButton, QDialog QPushButton {background-color: " + Color::DARK.name() + "; border: 1px solid " + Color::MAIN.name() + "; border-radius: 4px; padding: 5px 10px;}"
            "EditorPage QPushButton:hover, QDialog QPushButton:hover {background-color: " + Color::HOVER.name() + ";}"
            "EditorPage QPushButton:pressed, QDialog QPushButton:pressed {background-color: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "EditorPage QPushButton:disabled, QDialog QPushButton:disabled {border-color: " + Color::FADED_BORDER.name() + "; color: " + Color::FADED_TEXT.name() + ";}"
            "QLabel#libraryTitle {font-size: 18px; font-weight: bold;}"
            "QPushButton#variation {padding: 0;}"
            "LibraryPage QPushButton {padding: 5px 14px;}"
            "LibraryPage QPushButton#variation {padding: 0;}"
            "LibraryPage QPushButton#menu {padding-right: 26px;}"
            "LibraryPage QPushButton#menu::menu-indicator {subcontrol-origin: border; subcontrol-position: center right; right: 9px;}"
            "QWidget#previewPanel {background: " + Color::PREVIEW.name() + ";}"
            "PreviewPanel QToolButton {background-color: " + Color::DARK.name() + "; color: " + Color::BUTTON_TEXT.name() + "; border: 1px solid " + Color::BORDER.name() + "; border-radius: 4px; padding: 2px 8px; min-height: 18px;}"
            "PreviewPanel DropTile {padding: 2px 4px;}"
            "PreviewPanel QToolButton:hover {border-color: " + Color::MAIN.name() + ";}"
            "PreviewPanel QToolButton:checked {background-color: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "PreviewPanel QLabel {color: " + Color::MUTED.name() + ";}"
            "QMainWindow, QStackedWidget, QStackedWidget > EditorPage {background: " + Color::DARK.name() + ";}"
            "QToolBar {background: " + Color::BLACK.name() + "; border: none; spacing: 4px; padding: 6px;}"
            "QToolBar QToolButton {color: " + Color::STRONG.name() + "; border: 1px solid transparent; border-radius: 4px; padding: 4px 10px;}"
            "QToolBar QToolButton:hover {border-color: " + Color::MAIN.name() + ";}"
            "QToolBar QToolButton:disabled {color: " + Color::FAINT.name() + ";}"
            "QToolBar::separator {width: 1px; background: " + Color::HOVER.name() + "; margin: 3px 6px;}"
            "QListWidget#nav {background: " + Color::BLACK.name() + "; border: none; outline: none; padding-top: 6px;}"
            "QListWidget#nav::item {padding-left: 10px; border-left: 3px solid transparent; color: " + Color::NAV_TEXT.name() + ";}"
            "QListWidget#nav::item:hover {background: " + Color::SOFT.name() + ";}"
            "QListWidget#nav::item:selected {background: " + Color::DARK.name() + "; border-left: 3px solid " + Color::MAIN.name() + "; color: " + Color::STRONG.name() + ";}"
            "QScrollArea#preview {background: " + Color::PREVIEW.name() + ";}"
            "QScrollArea#preview > QWidget {background: " + Color::PREVIEW.name() + ";}"
            "QSplitter::handle {background: " + Color::BLACK.name() + "; width: 4px;}"
            "QStatusBar {background: " + Color::BLACK.name() + ";}"
            "QStatusBar::item {border: none;}"
            "QMenu {background: " + Color::DARK.name() + "; border: 1px solid " + Color::BORDER.name() + ";}"
            "QMenu::item {padding: 4px 24px;}"
            "QMenu::item:selected {background: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "QMenu::item:disabled {color: " + Color::FAINT.name() + ";}"
            "ConsolePad QPushButton {background: none; border: none; outline: none;}"
            "QWidget {color: " + Color::MAIN.name() + ";}"
            "QToolTip {padding-top: 3px; background: " + Color::MAIN.name() + ";}";

    a.setStyleSheet(styles);
    PopupFitter popups;
    a.installEventFilter(&popups);

    KameWidget k(NULL);
    k.show();

    // Files passed on the command line (and --screenshot <png> for automated checks).
    QStringList arguments = a.arguments().mid(1);
    int shot = arguments.indexOf("--screenshot");
    if (shot >= 0 && shot + 1 < arguments.size()) {
        QString target = arguments.takeAt(shot + 1);
        arguments.removeAt(shot);
        int page = arguments.indexOf("--page");
        if (page >= 0 && page + 1 < arguments.size()) {
            k.showPage(arguments.takeAt(page + 1).toInt());
            arguments.removeAt(page);
        }
        QTimer::singleShot(3500, &k, [&k, target]() {
            k.grab().save(target);
            QCoreApplication::exit(0);
        });
    }
    if (shot < 0 && settings.value("update/check", true).toBool()) {
        QTimer::singleShot(4000, &k, [&k]() { k.checkForUpdates(true); });
    }
    for (const QString &argument : arguments) {
        if (!argument.startsWith("-") && QFile::exists(argument)) {
            QString path = QFileInfo(argument).absoluteFilePath();
            QTimer::singleShot(500, &k, [&k, path]() { k.openAny(path); });
            break;
        }
    }

    QObject::connect(&a, &QGuiApplication::applicationStateChanged, &k, &KameWidget::handleFocus);

    return k.isValid ? a.exec() : 1;
}
