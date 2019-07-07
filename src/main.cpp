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

#include "kamewidget.h"

int main(int argc, char *argv[]) {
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

    QApplication a(argc, argv);

    qputenv("PATH", qEnvironmentVariable("PATH").toLocal8Bit() + ":" + QCoreApplication::applicationDirPath().toLocal8Bit());

    QIcon appIcon;
    appIcon.addFile(":/resources/icons/icon-64x64.png");
    a.setWindowIcon(appIcon);

    QPalette pal = QPalette();
    pal.setColor(QPalette::Window, QColor("#292F33"));
    pal.setColor(QPalette::Light, QColor("#292F33"));
    pal.setColor(QPalette::WindowText, QColor("#4A9A5A"));
    pal.setColor(QPalette::Base, QColor("#1C2023"));
    pal.setColor(QPalette::Text, QColor("#DAF8E0"));
    pal.setColor(QPalette::PlaceholderText, QColor("#4A9A5A"));
    pal.setColor(QPalette::Button, QColor("#292F33"));
    pal.setColor(QPalette::ButtonText, QColor("#4A9A5A"));
    pal.setColor(QPalette::BrightText, QColor("#DAF8E0"));
    pal.setColor(QPalette::Highlight, QColor("#00A800"));
    pal.setColor(QPalette::Link, QColor("#4A9A5A"));

    a.setPalette(pal);
    KameWidget k(NULL);
    k.show();

    QObject::connect(&a, &QGuiApplication::applicationStateChanged, &k, &KameWidget::handleFocus);

    QFont font = QFont("Nimbus Sans", 10);
    a.setFont(font);

    a.setStyleSheet("QScrollArea {background-color: transparent;}"
            "QScrollArea > QWidget > QWidget {background-color: transparent;}"
            "QScrollArea > QWidget > QScrollBar {background-color: #1C2023;}"
            "QScrollBar {background: #1C2023; border-radius: 7px;}"
            "QScrollBar:vertical {margin: 14px 0 14px 0;}"
            "QScrollBar:horizontal {margin: 0 14px 0 14px;}"
            "QScrollBar::handle {background: #292F33; border: 1px solid #4A9A5A; border-radius: 7px;}"
            "QScrollBar::handle:vertical {min-height: 14px;}"
            "QScrollBar::handle:horizontal {min-width: 14px;}"
            "QScrollBar::add-line, QScrollBar::sub-line {background: #292F33; border-radius: 7px; border: 1px solid #4A9A5A;}"
            "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {height: 14px;}"
            "QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal {width: 14px;}"
            "QScrollBar::add-line:vertical {subcontrol-position: bottom; subcontrol-origin: margin;}"
            "QScrollBar::sub-line:vertical {subcontrol-position: top; subcontrol-origin: margin;}"
            "QScrollBar::add-line:horizontal {subcontrol-position: right; subcontrol-origin: margin;}"
            "QScrollBar::sub-line:horizontal {subcontrol-position: left; subcontrol-origin: margin;}"
            "QScrollBar::left-arrow, QScrollBar::right-arrow, QScrollBar::up-arrow, QScrollBar::down-arrow {background: transparent; width: 5px; height: 5px;}"
            "QScrollBar::down-arrow {image: url(:resources/dock/arrowdown.png);}"
            "QScrollBar::up-arrow {image: url(:resources/dock/arrowup.png);}"
            "QScrollBar::left-arrow {image: url(:resources/dock/arrowleft.png);}"
            "QScrollBar::right-arrow {image: url(:resources/dock/arrowright.png);}"
            "QComboBox {color: #4A9A5A; border: 1px solid #4A9A5A; border-radius: 3px; background-color: #292F33; padding: 1px 3px; selection-background-color: #4A9A5A; selection-color: #DAF8E0;}"
            "QComboBox::down-arrow {image: url(:/resources/dock/arrowdown.png);}"
            "QComboBox::drop-down:button {border-left: 1px solid #4A9A5A; outline: none;}"
            "QComboBox QAbstractItemView {border: 1px solid #4A9A5A; background-color: #292F33; outline: none;}"
            "KameAccordion {outline: none; border: none;}"
            "ClickableFrame {background: #4A9A5A; outline: none; border: none;}"
            "ClickableFrame QLabel {color: #DAF8E0;}"
            "AudioPicker ClickableFrame {background: none;}"
            "AudioPicker ClickableFrame QLabel {color: #4A9A5A;}"
            "AudioPicker ContentPane .QFrame {background-color:#1C2023;}"
            "QFrame, ContentPane {outline: none; border: none;}"
            "KameDockWidget {"
            "titlebar-normal-icon: url(:/resources/dock/floatbutton.png);"
            "titlebar-close-icon: url(:/resources/dock/closebutton.png);}"
            "KameDockWidget::title {background: #1C2023;}"
            "KameDockWidget::close-button {background: transparent; border: none;}"
            "KameDockWidget::close-button:hover, KameDockWidget::float-button:hover {"
            "background: transparent; border: 1px solid #4A9A5A; border-radius: 3px;}"
            "ClickableFrame:hover {background-color: #1C2023;}"
            "QTabBar::tab {background-color: #292F33; border: 1px solid #4A9A5A; border-bottom: #292F33; outline: none; padding: 5px 10px; border-top-left-radius: 6px; border-top-right-radius: 6px;}"
            "QTabBar::tab:hover {border: 1px solid #DAF8E0; border-bottom: #292F33; color: #DAF8E0;}"
            "QTabBar::tab:selected {background-color: #4A9A5A; color: #DAF8E0; border: 1px solid #4A9A5A;}"
            "QTabBar::tab:!selected {margin-top: 3px;}"
            "KameSlider > QSlider::groove {border: none; background: transparent; height: 2px; color: #4A9A5A;}"
            "KameSlider > QSlider::sub-page, KameSlider > QSlider::add-page {"
            "margin-left: 7px; margin-right: 7px; background: #4A9A5A; height: 3px;"
            "}"
            "KameSlider > QSlider::handle {background: #292F33; margin-top: -7px; margin-bottom: -7px; width: 14px; height: 16px; border-radius: 8px; border: 1px solid #4A9A5A;}"
            "KameSlider > QSlider::handle:hover {border: 1px solid #DAF8E0;}"
            "ConsoleMenu > QPushButton {border: none; outline: none;}"
            "QLineEdit, QDoubleSpinBox, QSpinBox {color: #4A9A5A; selection-background-color: #4A9A5A;}"
            "QLineEdit:focus, QDoubleSpinBox:focus, QSpinBox:focus {border: 1px solid #4A9A5A; border-radius: 3px;}"
            "QDoubleSpinBox::up-button, QSpinBox::up-button, QDoubleSpinBox::down-button, QSpinBox::down-button {background: #292F33; outline: none;  border: none; border-image: none;}"
            "QDoubleSpinBox::up-button, QSpinBox::up-button {margin-top: -1px;}"
            "QDoubleSpinBox::down-button, QSpinBox::down-button {margin-bottom: -1px;}"
            "QDoubleSpinBox::up-button:disabled, QSpinBox::up-button:disabled, QDoubleSpinBox::up-button:off, QSpinBox::up-button:off, QDoubleSpinBox::down-button:disabled, QSpinBox::down-button:disabled, QDoubleSpinBox::down-button:off, QSpinBox::down-button:off {background: #20252A;}"
            "QDoubleSpinBox::up-button:pressed, QSpinBox::up-button:pressed, QDoubleSpinBox::down-button:pressed, QSpinBox::down-button:pressed {background: #22272A;}"
            "QDoubleSpinBox::up-arrow, QSpinBox::up-arrow {image: url(:/resources/dock/arrowup.png);}"
            "QDoubleSpinBox::down-arrow, QSpinBox::down-arrow {image: url(:/resources/dock/arrowdown.png);}"
            "QSpinBox:disabled {background:#292F33; color:#33513F;}"
            "QCheckBox {color: #4A9A5A;}"
            "QListView::item {color: #4A9A5A; padding: 3px 0 3px 0;}"
            "QListView::item:active {color: #4A9A5A; background: #1C2023;}"
            "QListView::item:selected, QListView::item:selected:active, QListView::item:selected:alternate {background: #4A9A5A; color: #DAF8E0;}"
            "QListView::item:alternate {background: #1D2225;}"
            "QListView::item:disabled, QListView::item:disabled:alternate {background:#292F33; color: #33513F;}"
            "QDialog QWidget {selection-background-color: #4A9A5A;}"
            "KameDockWidget QPushButton {background-color:#292F33; border: 1px solid #4A9A5A; border-radius:3px; padding: 5px;}"
            "KameDockWidget QPushButton:hover {background-color:#20252A;}"
            "KameDockWidget QPushButton:pressed {background-color:#4A9A5A; color:#DAF8E0;}"
            "KameDockWidget QPushButton:disabled {border-color:#33513F; color:#33513F;}"
            "ConsolePad QPushButton {background: none; border: none; outline: none;}"
            );

    return a.exec();
}
