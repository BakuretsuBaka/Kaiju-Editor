// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <QtWidgets>
#include <cmath>

#include "autocolors.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

namespace AutoColors {
    // The two most prominent hues of the wallpapers (or the top color), weighted by colorfulness.
    static QPair<int, int> dominantHues() {
        double bins[36] = {0};
        auto add = [&bins](const QColor &c, double weight) {
            if (c.hsvHue() >= 0) {
                bins[(c.hsvHue() / 10) % 36] += weight * c.hsvSaturationF() * c.valueF();
            }
        };
        QStringList images;
        if (SourceFile::topdraw >= 2) {
            images << SourceFile::toptexture;
        }
        if (SourceFile::bottomdraw == 2) {
            images << SourceFile::bottomtexture;
        }
        for (const QString &path : images) {
            QImage image = path.isEmpty() ? QImage() : QImage(path);
            if (image.isNull()) {
                continue;
            }
            image = image.scaled(96, 48);
            for (int y = 0; y < image.height(); y++) {
                for (int x = 0; x < image.width(); x++) {
                    QColor c = image.pixelColor(x, y);
                    add(c, c.alphaF());
                }
            }
        }
        add(qvariant_cast<QColor>(SourceFile::topcolors.value("color")), 5);
        add(SourceFile::bottomoutercolors.value("main"), 5);
        int first = 0;
        for (int i = 1; i < 36; i++) {
            if (bins[i] > bins[first]) {
                first = i;
            }
        }
        if (bins[first] <= 0) {
            return qMakePair(140, 190);
        }
        int second = -1;
        for (int i = 0; i < 36; i++) {
            int distance = std::min(std::abs(i - first), 36 - std::abs(i - first));
            if (distance >= 4 && bins[i] > bins[first] * 0.15 && (second < 0 || bins[i] > bins[second])) {
                second = i;
            }
        }
        int hue = first * 10 + 5;
        return qMakePair(hue, second < 0 ? (hue + 30) % 360 : second * 10 + 5);
    }

    static double luminance(const QColor &c) {
        auto channel = [](double v) { return v <= 0.03928 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
        return 0.2126 * channel(c.redF()) + 0.7152 * channel(c.greenF()) + 0.0722 * channel(c.blueF());
    }

    // Black or white, whichever reads better on the background.
    static QColor readable(const QColor &background) {
        double l = luminance(background);
        return (1.05 / (l + 0.05)) >= ((l + 0.05) / 0.05) ? QColor("#ffffff") : QColor("#101010");
    }

    void generate(Style style) {
        const double saturation[] = {0.45, 0.45, 0.9, 0.3};
        const double lightness[] = {0.76, 0.28, 0.5, 0.68};
        QPair<int, int> hues = dominantHues();
        double s = saturation[style];
        double base = lightness[style];
        auto tone = [&](int hue, double offset) {
            return QColor::fromHslF(hue / 360.0, s, qBound(0.04, base + offset, 0.96));
        };
        QColor main = tone(hues.first, 0);
        QColor dark = tone(hues.first, -0.18);
        QColor light = tone(hues.first, 0.18);
        QColor shadow = tone(hues.first, -0.25);
        QColor translucent = shadow;
        translucent.setAlpha(0x80);
        QColor accent = tone(hues.second, 0.05);
        QColor glow = tone(hues.second, 0.22);
        QColor text = readable(main);

        auto fill = [&](QMap<QString, QColor> &map) {
            map["dark"] = dark; map["main"] = main; map["light"] = light; map["shadow"] = shadow;
        };
        fill(SourceFile::foldercolors);
        fill(SourceFile::filecolors);
        SourceFile::filecolors["shadow"] = translucent;
        fill(SourceFile::arrowbuttonbasecolors);
        SourceFile::arrowbuttonbasecolors["shadow"] = translucent;
        fill(SourceFile::folderviewcolors);
        SourceFile::folderviewcolors["shadow"] = translucent;
        fill(SourceFile::bottomcornercolors);
        SourceFile::bottomcornercolors["iconmain"] = text;
        SourceFile::bottomcornercolors["iconlight"] = light;
        SourceFile::bottomcornercolors["icontextmain"] = text;

        SourceFile::cursorcolors["dark"] = tone(hues.second, -0.2);
        SourceFile::cursorcolors["main"] = accent;
        SourceFile::cursorcolors["light"] = tone(hues.second, 0.2);
        SourceFile::cursorcolors["glow"] = glow;

        for (auto *map : {&SourceFile::opencolors, &SourceFile::closecolors, &SourceFile::folderbackbuttoncolors}) {
            (*map)["dark"] = dark; (*map)["main"] = main; (*map)["light"] = light;
            (*map)["glow"] = glow; (*map)["shadow"] = translucent;
            (*map)["textmain"] = text; (*map)["textselected"] = readable(accent);
            (*map)["textshadow"] = readable(text);
        }

        SourceFile::arrowbuttonarrowcolors["border"] = shadow;
        SourceFile::arrowbuttonarrowcolors["unpressed"] = text;
        SourceFile::arrowbuttonarrowcolors["pressed"] = glow;

        SourceFile::topcornercolors["main"] = main;
        SourceFile::topcornercolors["light"] = light;
        SourceFile::topcornercolors["shadow"] = shadow;
        SourceFile::topcornercolors["textmain"] = text;

        SourceFile::gametextcolors["main"] = main;
        SourceFile::gametextcolors["light"] = light;
        SourceFile::gametextcolors["shadow"] = translucent;
        SourceFile::gametextcolors["textmain"] = text;
        SourceFile::demotextcolors["main"] = main;
        SourceFile::demotextcolors["textmain"] = text;

        SourceFile::cursorcolorEnabled = SourceFile::foldercolorEnabled = SourceFile::filecolorEnabled = true;
        SourceFile::openclosecolorEnabled = SourceFile::folderbackbuttoncolorEnabled = true;
        SourceFile::arrowbuttonbasecolorEnabled = SourceFile::arrowbuttonarrowcolorEnabled = true;
        SourceFile::bottomcornercolorEnabled = SourceFile::topcornercolorEnabled = true;
        SourceFile::folderviewcolorEnabled = SourceFile::gametextcolorEnabled = SourceFile::demotextcolorEnabled = true;
    }

    void run(KameWidget *window) {
        QStringList styles = QStringList() << QObject::tr("Light") << QObject::tr("Dark") << QObject::tr("Vivid") << QObject::tr("Soft");
        bool ok = false;
        QString choice = QInputDialog::getItem(window, QObject::tr("Auto Colors"),
            QObject::tr("Pick every theme color from the screen images.\nUndo brings your colors back.\n\nStyle:"), styles, 0, false, &ok);
        if (ok) {
            Style style = static_cast<Style>(styles.indexOf(choice));
            window->applyEdit([style]() { generate(style); });
            window->showPage(KameWidget::COLORS);
        }
    }
}
