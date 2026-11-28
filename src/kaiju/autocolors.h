// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef AUTOCOLORS_H
#define AUTOCOLORS_H

class KameWidget;

namespace AutoColors {
    enum Style { LIGHT, DARK, VIVID, SOFT };
    // Fills every theme color from the screen images (the change can be undone).
    void generate(Style style);
    void run(KameWidget *window);
}

#endif // AUTOCOLORS_H
