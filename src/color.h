// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef COLOR_H
#define COLOR_H

#include <QColor>
#include <QString>

// The colors of the interface. They are set once, before any window is made, from the chosen
// appearance (light or dark) and accent color.
class Color {
    public:
        static QColor MAIN;         // the accent
        static QColor DARK;         // panels
        static QColor BLACK;        // bars, lists and text fields
        static QColor LIGHT;        // text and icons on the accent
        static QColor STRONG;       // text and icons that stand out on panels
        static QColor HIDDEN;       // header of a group that is switched off
        static QColor HOVER_HEADER; // header under the pointer
        static QColor FADED_BORDER; // outline of something unavailable
        static QColor FADED_TEXT;
        static QColor BORDER;       // neutral outlines
        static QColor HOVER;        // button under the pointer
        static QColor SOFT;         // sidebar entry under the pointer
        static QColor PRESSED;
        static QColor ALTERNATE;    // every other list row
        static QColor PREVIEW;      // behind the console
        static QColor NAV_TEXT;
        static QColor BUTTON_TEXT;
        static QColor MUTED;
        static QColor FAINT;

        // The accent the app has by default.
        static const QColor DEFAULT_ACCENT;
        // The green of Kaiju's first look. The arrow pictures are drawn in it, and picking it
        // brings back that hand-tuned dark theme.
        static const QColor CLASSIC_GREEN;
        static void load(bool light, const QColor &accent);
        // WCAG contrast ratio, 1 to 21.
        static double contrast(const QColor &first, const QColor &second);
};

#endif // COLOR_H
