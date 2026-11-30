// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#ifndef EXTRAS_H
#define EXTRAS_H

#include <QColor>
#include <QImage>
#include <QJsonObject>
#include <QString>
#include <QStringList>
#include <functional>

class KameWidget;
class QWidget;

namespace Extras {
    // Rows of one picture hidden by the hinge between the screens, per console.
    struct Console {
        const char *name;
        int gap;
        const char *skin; // the preview skin of this console, if there is one
    };
    QList<Console> consoles();

    // Cuts one picture into both wallpaper textures so it runs on across the screens.
    void splitBothScreens(const QImage &source, bool crop, int gap, QImage *top, QImage *bottom);
    // The reverse: both visible areas as they sit on the console.
    QImage joinBothScreens(const QImage &top, const QImage &bottom, int gap);
    // Asks for the picture when path is empty.
    void importBothScreens(KameWidget *window, QString path = QString());
    void exportBothScreens(KameWidget *window);

    // Theme colors or screen settings as a JSON file, to move between themes.
    QJsonObject colorsToJson();
    void colorsFromJson(const QJsonObject &object);
    QJsonObject flagsToJson();
    void flagsFromJson(const QJsonObject &object);
    void exportSettings(KameWidget *window, bool flags);
    void importSettings(KameWidget *window);

    // Reasons the open theme would not work properly on a console.
    QStringList themeProblems();
    // True if there are none, or the user wants to continue anyway.
    bool confirmProblems(QWidget *parent);

    void exportMusic(KameWidget *window);
    void importSoundSet(KameWidget *window);
    void exportSoundSet(KameWidget *window);

    // Lets the user click anywhere on a screen and reports the color there.
    void pickScreenColor(std::function<void(const QColor &)> picked);
}

#endif // EXTRAS_H
