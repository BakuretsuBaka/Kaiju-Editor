// This file is part of Kaiju Editor, a fork of Kame Editor.
// Kaiju Editor is free software under the GNU GPL v3 or later.
//
// The method follows AutoColors.cs of Umami 3DS Theme Editor (GPL v3).

#include <QtWidgets>
#include <algorithm>
#include <cmath>

#include "autocolors.h"
#include "../kamewidget.h"
#include "../sourcefile.h"

// A scheme is built from the wallpapers that are shown: a base tone (what most of the bottom screen
// looks like), an accent (the most colorful tone that stands out from it) and text that can be read
// on top. The work happens in OKLab, where equal steps look equally bright.
namespace {
    double linear(double v) {
        return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4);
    }

    // OKLCh color: lightness 0 to 1, chroma, and hue in degrees.
    struct Lch {
        double l, c, h;

        Lch(double lightness = 0, double chroma = 0, double hue = 0)
            : l(qBound(0.0, lightness, 1.0)), c(std::max(0.0, chroma)), h(std::fmod(std::fmod(hue, 360) + 360, 360)) {}

        Lch lighter(double amount) const { return Lch(l + amount, c, h); }
        Lch darker(double amount) const { return Lch(l - amount, c, h); }
        double a() const { return c * std::cos(qDegreesToRadians(h)); }
        double b() const { return c * std::sin(qDegreesToRadians(h)); }

        static Lch fromLab(double lightness, double a, double b) {
            return Lch(lightness, std::sqrt(a * a + b * b), qRadiansToDegrees(std::atan2(b, a)));
        }

        static double distance(const Lch &x, const Lch &y) {
            return std::sqrt(std::pow(x.l - y.l, 2) + std::pow(x.a() - y.a(), 2) + std::pow(x.b() - y.b(), 2));
        }

        static Lch from(const QColor &color) {
            const double r = linear(color.redF()), g = linear(color.greenF()), bl = linear(color.blueF());
            const double x = std::cbrt(0.4122214708 * r + 0.5363325363 * g + 0.0514459929 * bl);
            const double y = std::cbrt(0.2119034982 * r + 0.6806995451 * g + 0.1073969566 * bl);
            const double z = std::cbrt(0.0883024619 * r + 0.2817188376 * g + 0.6299787005 * bl);
            return fromLab(0.2104542553 * x + 0.7936177850 * y - 0.0040720468 * z,
                           1.9779984951 * x - 2.4285922050 * y + 0.4505937099 * z,
                           0.0259040371 * x + 0.7827717662 * y - 0.8086757660 * z);
        }

        // Back to sRGB. Chroma is reduced until the color fits, instead of clipping the channels.
        QColor color() const {
            double chroma = c, rgb[3];
            bool fits = false;
            for (int i = 0; i < 24 && !fits; i++) {
                fits = toLinear(chroma, rgb) || chroma < 1e-4;
                if (!fits) {
                    chroma *= 0.85;
                }
            }
            if (!fits) {
                toLinear(0, rgb);
            }
            auto encode = [](double v) {
                v = qBound(0.0, v, 1.0);
                const double s = v <= 0.0031308 ? v * 12.92 : 1.055 * std::pow(v, 1 / 2.4) - 0.055;
                return static_cast<int>(std::lround(qBound(0.0, s, 1.0) * 255));
            };
            return QColor(encode(rgb[0]), encode(rgb[1]), encode(rgb[2]));
        }

        bool toLinear(double chroma, double *rgb) const {
            const double pa = chroma * std::cos(qDegreesToRadians(h)), pb = chroma * std::sin(qDegreesToRadians(h));
            const double x = std::pow(l + 0.3963377774 * pa + 0.2158037573 * pb, 3);
            const double y = std::pow(l - 0.1055613458 * pa - 0.0638541728 * pb, 3);
            const double z = std::pow(l - 0.0894841775 * pa - 1.2914855480 * pb, 3);
            rgb[0] = 4.0767416621 * x - 3.3077115913 * y + 0.2309699292 * z;
            rgb[1] = -1.2684380046 * x + 2.6097574011 * y - 0.3413193965 * z;
            rgb[2] = -0.0041960863 * x - 0.7034186147 * y + 1.7076147010 * z;
            return std::all_of(rgb, rgb + 3, [](double v) { return v >= -1e-4 && v <= 1 + 1e-4; });
        }
    };

    // WCAG contrast ratio, 1 to 21.
    double contrast(const Lch &first, const Lch &second) {
        auto luminance = [](const QColor &c) {
            return 0.2126 * linear(c.redF()) + 0.7152 * linear(c.greenF()) + 0.0722 * linear(c.blueF());
        };
        const double x = luminance(first.color()), y = luminance(second.color());
        return (std::max(x, y) + 0.05) / (std::min(x, y) + 0.05);
    }

    // Moves the lightness until the color reaches the contrast ratio against the background.
    Lch readable(const Lch &color, const Lch &background, double ratio) {
        if (contrast(color, background) >= ratio) {
            return color;
        }
        const int away = background.l > 0.55 ? -1 : 1;
        for (double step = 0.02; step <= 1.0; step += 0.02) {
            for (int direction : {away, -away}) {
                const Lch moved(color.l + direction * step, color.c, color.h);
                if (contrast(moved, background) >= ratio) {
                    return moved;
                }
            }
        }
        return background.l > 0.55 ? Lch(0) : Lch(1);
    }

    Lch mix(const Lch &x, const Lch &y, double t) {
        return Lch::fromLab(x.l + (y.l - x.l) * t, x.a() + (y.a() - x.a()) * t, x.b() + (y.b() - x.b()) * t);
    }

    struct Cluster {
        Lch color;
        double weight;
    };

    // Color groups of the visible part of a wallpaper, the one covering the most first.
    QList<Cluster> clusters(const QString &path, int screenWidth) {
        QList<Cluster> result;
        const QImage image = path.isEmpty() ? QImage() : QImage(path).convertToFormat(QImage::Format_ARGB32);
        if (image.isNull() || (image.width() == 64 && image.height() == 64)) {
            return result;
        }
        const int width = std::min(image.width(), image.width() >= 1024 ? 1008 : screenWidth);
        const int height = std::min(image.height(), 240);
        // Buckets of 4 bits per channel, sampling every second pixel.
        struct Bucket { double r = 0, g = 0, b = 0; int count = 0; };
        QMap<int, Bucket> buckets;
        int total = 0;
        for (int y = 0; y < height; y += 2) {
            for (int x = 0; x < width; x += 2) {
                const QRgb pixel = image.pixel(x, y);
                Bucket &bucket = buckets[(qRed(pixel) >> 4) << 8 | (qGreen(pixel) >> 4) << 4 | (qBlue(pixel) >> 4)];
                bucket.r += qRed(pixel);
                bucket.g += qGreen(pixel);
                bucket.b += qBlue(pixel);
                bucket.count++;
                total++;
            }
        }
        QList<Bucket> ordered = buckets.values();
        std::stable_sort(ordered.begin(), ordered.end(), [](const Bucket &x, const Bucket &y) { return x.count > y.count; });
        // Merge buckets that look alike.
        for (const Bucket &bucket : ordered) {
            const Lch color = Lch::from(QColor(static_cast<int>(bucket.r / bucket.count), static_cast<int>(bucket.g / bucket.count),
                                               static_cast<int>(bucket.b / bucket.count)));
            auto near = std::find_if(result.begin(), result.end(), [&color](const Cluster &k) { return Lch::distance(k.color, color) < 0.07; });
            if (near != result.end()) {
                near->weight += double(bucket.count) / total;
            } else {
                result.append({color, double(bucket.count) / total});
            }
        }
        result.erase(std::remove_if(result.begin(), result.end(), [](const Cluster &k) { return k.weight < 0.002; }), result.end());
        std::stable_sort(result.begin(), result.end(), [](const Cluster &x, const Cluster &y) { return x.weight > y.weight; });
        return result.mid(0, 24);
    }

    double hueDistance(double x, double y) {
        const double d = std::fabs(std::fmod(std::fmod(x - y, 360) + 360, 360));
        return std::min(d, 360 - d);
    }

    // The main accent is the most colorful group that differs from the base, weighted by how much it
    // covers. The second also differs in hue. Gray pictures get a calm stock accent.
    QPair<Lch, Lch> pickAccents(const QList<Cluster> &found, const Lch &base) {
        auto score = [&base](const Cluster &k) {
            return k.color.c * std::sqrt(k.weight) * std::min(1.0, Lch::distance(k.color, base) / 0.15);
        };
        QList<Cluster> colorful;
        for (const Cluster &k : found) {
            if (k.color.c > 0.045) {
                colorful << k;
            }
        }
        std::stable_sort(colorful.begin(), colorful.end(), [&score](const Cluster &x, const Cluster &y) { return score(x) > score(y); });
        if (colorful.isEmpty()) {
            // A pale wallpaper gets a stronger version of its own hue.
            const Cluster *tinted = nullptr;
            for (const Cluster &k : found) {
                if (k.color.c > 0.015 && (tinted == nullptr || k.color.c * std::sqrt(k.weight) > tinted->color.c * std::sqrt(tinted->weight))) {
                    tinted = &k;
                }
            }
            if (tinted != nullptr) {
                const Lch own(std::min(tinted->color.l, 0.8), std::max(tinted->color.c * 2.5, 0.11), tinted->color.h);
                return {own, Lch(own.l, own.c, own.h + 150)};
            }
            const Lch stock = Lch::from(QColor(0x5a, 0xc8, 0xe6));
            return {stock, Lch(stock.l, stock.c, stock.h + 140)};
        }
        const Lch first = colorful.first().color;
        for (int i = 1; i < colorful.size(); i++) {
            if (hueDistance(colorful[i].color.h, first.h) > 45) {
                return {first, colorful[i].color};
            }
        }
        return {first, Lch(first.l, first.c, first.h + 150)};
    }

    struct Scheme {
        Lch base;     // dominant wallpaper tone
        Lch surface;  // buttons, bars and file icons
        Lch accent;   // folders, cursor and arrows
        Lch text;     // text on surfaces
        Lch contrast; // the opposite surface, used for the Close button
    };

    // An accent bright and colorful enough to read as one, keeping its hue.
    Lch vibrant(const Lch &color, double lightness) {
        return Lch(qBound(lightness - 0.08, color.l, lightness + 0.08), std::max(color.c, 0.11), color.h);
    }

    Scheme build(AutoColors::Style style) {
        // Only the pictures the screens show right now count.
        const QList<Cluster> bottom = SourceFile::bottomdraw == 2
            ? clusters(SourceFile::bottomtexture.value(SourceFile::bottomframe), 320) : QList<Cluster>();
        const QList<Cluster> top = SourceFile::topdraw == 3
            ? clusters(SourceFile::toptexture.value(SourceFile::topframe), 412) : QList<Cluster>();
        Scheme s;
        // Without a wallpaper the look of the standard HOME Menu is the starting point.
        s.base = !bottom.isEmpty() ? bottom.first().color : !top.isEmpty() ? top.first().color : Lch::from(QColor(0xe9, 0xe9, 0xea));
        const QPair<Lch, Lch> accents = pickAccents(bottom + top, s.base);
        const Lch accent = accents.first, second = accents.second;
        switch (style) {
            case AutoColors::DARK:
                s.surface = Lch(0.30, std::min(s.base.c * 0.8, 0.05), s.base.h);
                s.accent = vibrant(accent, 0.72);
                break;
            case AutoColors::VIVID:
                s.surface = Lch(0.90, std::min(accent.c * 0.35, 0.07), accent.h);
                s.accent = vibrant(second, 0.66);
                break;
            case AutoColors::SOFT:
                s.surface = Lch(0.92, std::min(std::max(s.base.c, accent.c) * 0.25, 0.04), accent.h);
                s.accent = Lch(0.80, std::min(accent.c * 0.6, 0.10), accent.h);
                break;
            default:
                s.surface = Lch(0.94, std::min(s.base.c, 0.03), s.base.h);
                s.accent = vibrant(accent, 0.70);
                break;
        }
        const bool light = s.surface.l > 0.6;
        s.text = readable(Lch(light ? 0.28 : 0.95, std::min(s.surface.c, 0.02), s.surface.h), s.surface, 4.5);
        s.contrast = light ? Lch(0.34, std::min(s.surface.c + 0.01, 0.04), s.surface.h)
                           : Lch(0.86, std::min(s.surface.c, 0.03), s.surface.h);
        return s;
    }

    // The open and close buttons, including the folder settings button that shares their layout.
    void fillButton(QMap<QString, QVariant> &map, const Lch &face, const Lch &text, const Lch &accent, const Lch &shadow) {
        const Lch pressed = mix(face, accent, 0.35).darker(face.l > 0.6 ? 0.14 : -0.10);
        map["main"] = face.color();
        map["light"] = face.lighter(0.06).color();
        map["dark"] = pressed.color();
        map["glow"] = accent.color();
        map["shadow"] = shadow.color();
        map["textmain"] = readable(text, face, 4.5).color();
        map["textselected"] = readable(text, pressed, 4.5).color();
        map["textshadow"] = face.lighter(face.l > 0.6 ? 0.06 : -0.06).color();
    }
}

namespace AutoColors {
    QList<QColor> swatches(Style style) {
        const Scheme s = build(style);
        return {s.surface.color(), s.accent.color(), s.base.color(), s.text.color()};
    }

    void generate(Style style) {
        const Scheme s = build(style);
        const Lch surface = s.surface, accent = s.accent;
        const bool light = surface.l > 0.6;
        const Lch dark(0.16, std::min(s.base.c, 0.03), s.base.h);

        auto shades = [](QMap<QString, QColor> &map, const Lch &main, const Lch &lighter, const Lch &darker, const Lch &shadow) {
            map["main"] = main.color();
            map["light"] = lighter.color();
            map["dark"] = darker.color();
            map["shadow"] = shadow.color();
        };

        shades(SourceFile::foldercolors, accent, accent.lighter(0.13), accent.darker(0.16), dark);
        shades(SourceFile::filecolors, surface, surface.lighter(0.04), surface.darker(0.13), dark);

        // The cursor frames icons on the wallpaper, so it has to stand out from the base tone.
        const Lch cursor = readable(accent.lighter(0.06), s.base, 1.8);
        SourceFile::cursorcolors["main"] = cursor.color();
        SourceFile::cursorcolors["glow"] = cursor.lighter(0.08).color();
        SourceFile::cursorcolors["light"] = cursor.lighter(0.05).color();
        SourceFile::cursorcolors["dark"] = cursor.darker(0.05).color();

        fillButton(SourceFile::opencolors, surface, s.text, accent, dark);
        // As on the console, Close is the opposite of Open.
        fillButton(SourceFile::closecolors, s.contrast,
                   readable(s.contrast.l > 0.6 ? s.text : Lch(0.95, 0.01, s.contrast.h), s.contrast, 4.5), accent, dark);

        shades(SourceFile::bottomcornercolors, surface, surface.lighter(0.04), surface.darker(0.09), surface.darker(0.20));
        const Lch icon = readable(accent, surface, 3);
        SourceFile::bottomcornercolors["iconlight"] = icon.lighter(0.04).color();
        SourceFile::bottomcornercolors["iconmain"] = icon.darker(0.10).color();
        SourceFile::bottomcornercolors["icontextmain"] = s.text.color();

        SourceFile::topcornercolors["main"] = surface.color();
        SourceFile::topcornercolors["light"] = surface.lighter(0.04).color();
        SourceFile::topcornercolors["shadow"] = surface.darker(0.12).color();
        SourceFile::topcornercolors["textmain"] = s.text.color();

        shades(SourceFile::arrowbuttonbasecolors, surface, surface.lighter(0.06), surface.darker(0.11), dark);

        const Lch arrow = readable(accent.darker(0.04), surface, 3);
        SourceFile::arrowbuttonarrowcolors["unpressed"] = arrow.color();
        SourceFile::arrowbuttonarrowcolors["pressed"] = arrow.darker(0.14).color();
        SourceFile::arrowbuttonarrowcolors["border"] = arrow.darker(0.24).color();

        const Lch backArrow = readable(accent.darker(0.04), surface.darker(0.03), 3);
        SourceFile::folderbackbuttoncolors["light"] = surface.lighter(0.04).color();
        SourceFile::folderbackbuttoncolors["main"] = surface.darker(0.06).color();
        SourceFile::folderbackbuttoncolors["dark"] = surface.darker(0.26).color();
        SourceFile::folderbackbuttoncolors["shadow"] = dark.color();
        SourceFile::folderbackbuttoncolors["glow"] = accent.color();
        SourceFile::folderbackbuttoncolors["textmain"] = backArrow.color();
        SourceFile::folderbackbuttoncolors["textselected"] = backArrow.darker(0.14).color();
        SourceFile::folderbackbuttoncolors["textshadow"] = surface.lighter(0.08).color();

        // The rounded panels: a light rim, a darker middle line and the drop shadow.
        auto panel = [&](QMap<QString, QColor> &map, const Lch &main) {
            shades(map, main, main.lighter(0.05), main.darker(0.30), dark);
        };
        panel(SourceFile::folderviewcolors, mix(surface, s.base, 0.35).darker(light ? 0.05 : -0.04));

        SourceFile::gametextcolors["main"] = surface.color();
        SourceFile::gametextcolors["light"] = surface.lighter(0.05).color();
        SourceFile::gametextcolors["shadow"] = dark.color();
        SourceFile::gametextcolors["textmain"] = s.text.color();

        const Lch demo = accent.darker(0.22);
        SourceFile::demotextcolors["main"] = demo.color();
        SourceFile::demotextcolors["textmain"] = readable(Lch(0.97, 0.01, demo.h), demo, 4.5).color();

        // Plain backgrounds only exist in the solid color modes; how screens are drawn never changes.
        if (SourceFile::bottomdraw == 1) {
            panel(SourceFile::bottominnercolors, Lch(light ? 0.86 : 0.30, std::min(s.base.c, 0.06), s.base.h));
            const Lch outer(light ? 0.80 : 0.24, std::min(s.base.c, 0.06), s.base.h);
            SourceFile::bottomoutercolors["main"] = outer.color();
            SourceFile::bottomoutercolors["dark"] = outer.darker(0.05).color();
            SourceFile::bottomoutercolors["light"] = outer.lighter(0.02).color();
        }
        if (SourceFile::topdraw == 1 || SourceFile::topdraw == 2) {
            SourceFile::topcolors["color"] = Lch(light ? 0.84 : 0.26, std::min(s.base.c, 0.07), s.base.h).color();
        }

        SourceFile::cursorcolorEnabled = SourceFile::foldercolorEnabled = SourceFile::filecolorEnabled = true;
        SourceFile::openclosecolorEnabled = SourceFile::folderbackbuttoncolorEnabled = true;
        SourceFile::arrowbuttonbasecolorEnabled = SourceFile::arrowbuttonarrowcolorEnabled = true;
        SourceFile::bottomcornercolorEnabled = SourceFile::topcornercolorEnabled = true;
        SourceFile::folderviewcolorEnabled = SourceFile::gametextcolorEnabled = SourceFile::demotextcolorEnabled = true;
    }

    // Asks for a style, showing the main colors each one would use.
    void run(KameWidget *window) {
        const QStringList styles = QStringList() << QObject::tr("Light") << QObject::tr("Dark") << QObject::tr("Vivid") << QObject::tr("Soft");
        QDialog dialog(window);
        dialog.setWindowTitle(QObject::tr("Auto Colors"));
        QLabel *hint = new QLabel(QObject::tr("Pick every theme color from the screen images.\nUndo brings your colors back.\n\nStyle:"));
        hint->setWordWrap(true);
        QListWidget *list = new QListWidget();
        list->setIconSize(QSize(120, 28));
        for (int i = 0; i < styles.size(); i++) {
            QPixmap picture(240, 56);
            picture.fill(Qt::transparent);
            QPainter painter(&picture);
            const QList<QColor> colors = swatches(static_cast<Style>(i));
            for (int c = 0; c < colors.size(); c++) {
                painter.fillRect(c * 60, 0, 56, 56, colors[c]);
            }
            painter.end();
            // The same picture when selected, so the colors are not tinted by the highlight.
            QIcon icon(picture);
            icon.addPixmap(picture, QIcon::Selected);
            new QListWidgetItem(icon, styles[i], list);
        }
        list->setCurrentRow(0);
        list->setMinimumSize(340, 170);
        QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
        QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        QObject::connect(list, &QListWidget::itemDoubleClicked, &dialog, &QDialog::accept);
        QVBoxLayout *layout = new QVBoxLayout(&dialog);
        layout->addWidget(hint);
        layout->addWidget(list);
        layout->addWidget(buttons);
        if (dialog.exec() == QDialog::Accepted) {
            const Style style = static_cast<Style>(list->currentRow());
            window->applyEdit([style]() { generate(style); });
            window->showPage(KameWidget::COLORS);
        }
    }
}
