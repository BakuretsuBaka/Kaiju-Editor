// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef APPEARANCE_H
#define APPEARANCE_H

#include <functional>
#include <QObject>

// Styles the app after the chosen appearance and accent color, also while it is running.
class Appearance : public QObject {
    Q_OBJECT
    public:
        static Appearance *instance();
        // Reads the settings, sets the colors and restyles everything.
        static void apply();
        // Runs paint now and again after every change of colors, for as long as context exists.
        // For anything that copies a color instead of looking it up while drawing.
        static void follow(QObject *context, std::function<void()> paint);

    signals:
        void changed();

    private:
        Appearance();
        static bool wantsLight();
};

#endif // APPEARANCE_H
