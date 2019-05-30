#include <QApplication>

#include "kamewidget.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    QPalette pal = QPalette();
    pal.setColor(QPalette::Window, QColor("#292F33"));
    pal.setColor(QPalette::Light, QColor("#292F33"));
    pal.setColor(QPalette::WindowText, QColor("#4A9A5A"));
    pal.setColor(QPalette::Highlight, QColor("#00A800"));
    pal.setColor(QPalette::Link, QColor("#4A9A5A"));

    a.setPalette(pal);

    KameWidget k(NULL);
    k.show();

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
            "KameAccordion {outline: none; border: none;}"
            "ClickableFrame {background: #4A9A5A; outline: none; border: none;}"
            "ClickableFrame QLabel {color: #DAF8E0;}"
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
            );

    return a.exec();
}
