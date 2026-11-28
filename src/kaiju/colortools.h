// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef COLORTOOLS_H
#define COLORTOOLS_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class KameWidget;
class ColorWidget;

// Bar above the color groups: filter, Auto Colors, image palette and copy / paste of color groups.
class ColorTools : public QWidget {
    Q_OBJECT
    public:
        ColorTools(KameWidget *window, ColorWidget *colors);

    protected:
        void showEvent(QShowEvent *event) override;

    private:
        void filter(const QString &text);
        void refreshPalette();
        void groupMenu(const QString &key, const QPoint &position);
        void copyGroup(const QString &key);
        void pasteGroup(const QString &key);
        void fillUnset(const QString &key);

        KameWidget *_window;
        ColorWidget *_colors;
        QList<QPushButton*> _palette;
        QLabel *_paletteTitle;
        QString _paletteSource;
};

#endif // COLORTOOLS_H
