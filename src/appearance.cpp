// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QApplication>
#include <QImage>
#include <QPalette>
#include <QPainter>
#include <QSettings>
#include <QStyleHints>
#include <QTemporaryDir>

#include "appearance.h"
#include "color.h"

Appearance::Appearance() {
    // In automatic mode the app changes along with the device.
    connect(QGuiApplication::styleHints(), &QStyleHints::colorSchemeChanged, this, []() {
        if (QSettings().value("appearance").toString() == "auto" && wantsLight() != (Color::DARK.lightness() > 128)) {
            apply();
        }
    });
}

Appearance *Appearance::instance() {
    static Appearance *appearance = new Appearance();
    return appearance;
}

bool Appearance::wantsLight() {
    const QString appearance = QSettings().value("appearance", "dark").toString();
    return appearance == "light"
        || (appearance == "auto" && QGuiApplication::styleHints()->colorScheme() == Qt::ColorScheme::Light);
}

void Appearance::follow(QObject *context, std::function<void()> paint) {
    paint();
    connect(instance(), &Appearance::changed, context, paint);
}

void Appearance::apply() {
    instance();
    static bool applying = false;
    if (applying) {
        return;
    }
    applying = true;
    // Checkboxes, sliders and title bars are drawn by the system, so tell it which look to use.
    const QString appearance = QSettings().value("appearance", "dark").toString();
    if (appearance == "auto") {
        QGuiApplication::styleHints()->unsetColorScheme();
    } else {
        QGuiApplication::styleHints()->setColorScheme(appearance == "light" ? Qt::ColorScheme::Light : Qt::ColorScheme::Dark);
    }
    Color::load(wantsLight(), QColor(QSettings().value("accent").toString()));

    // The arrow pictures are green; for any other accent they are repainted into a temporary folder.
    static QTemporaryDir arrows;
    auto arrow = [](const QString &name) {
        const QString original = ":/resources/dock/" + name + ".png";
        if (Color::MAIN == Color::CLASSIC_GREEN || !arrows.isValid()) {
            return original;
        }
        QImage picture = QImage(original).convertToFormat(QImage::Format_ARGB32_Premultiplied);
        QPainter painter(&picture);
        painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
        painter.fillRect(picture.rect(), Color::MAIN);
        painter.end();
        // Qt remembers pictures by their path, so every color gets its own.
        const QString path = arrows.filePath(name + Color::MAIN.name().mid(1) + ".png");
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

    qApp->setPalette(pal);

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
            // The panels layout (like Kame Editor).
            "QDockWidget {color: " + Color::STRONG.name() + ";}"
            "QDockWidget {titlebar-normal-icon: url(:/resources/dock/floatbutton.png); titlebar-close-icon: url(:/resources/dock/closebutton.png);}"
            "QDockWidget::title {background: " + Color::BLACK.name() + "; padding: 6px 8px; text-align: left;}"
            "QDockWidget::close-button, QDockWidget::float-button {background: transparent; border: none; subcontrol-origin: padding;}"
            "QDockWidget::close-button {subcontrol-position: top right; right: 4px;}"
            "QDockWidget::float-button {subcontrol-position: top right; right: 24px;}"
            "QDockWidget::close-button:hover, QDockWidget::float-button:hover {border: 1px solid " + Color::MAIN.name() + "; border-radius: 3px;}"
            "QDockWidget > EditorPage {background: " + Color::DARK.name() + ";}"
            "QMainWindow::separator {background: " + Color::BLACK.name() + "; width: 4px; height: 4px;}"
            "QMainWindow#kame, QScrollArea#preview[kame=\"true\"], QScrollArea#preview[kame=\"true\"] > QWidget {background: transparent;}"
            "QMainWindow#kame QDockWidget {background: " + Color::DARK.name() + ";}"
            "QStatusBar {background: " + Color::BLACK.name() + ";}"
            "QStatusBar::item {border: none;}"
            "QMenu {background: " + Color::DARK.name() + "; border: 1px solid " + Color::BORDER.name() + ";}"
            "QMenu::item {padding: 4px 24px;}"
            "QMenu::item:selected {background: " + Color::MAIN.name() + "; color: " + Color::LIGHT.name() + ";}"
            "QMenu::item:disabled {color: " + Color::FAINT.name() + ";}"
            "ConsolePad QPushButton {background: none; border: none; outline: none;}"
            "QWidget {color: " + Color::MAIN.name() + ";}"
            "QToolTip {padding-top: 3px; background: " + Color::MAIN.name() + ";}";

    qApp->setStyleSheet(styles);
    emit instance()->changed();
    applying = false;
}
