// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <algorithm>
#include <cmath>

#include "color.h"

const QColor Color::DEFAULT_ACCENT = QColor("#45a463");

// The values below are the default look: dark with a green accent.
QColor Color::MAIN = QColor("#45a463");
QColor Color::DARK = QColor("#262932");
QColor Color::BLACK = QColor("#1a1c23");
QColor Color::LIGHT = QColor("#e6ffea");
QColor Color::STRONG = QColor("#e6ffea");
QColor Color::HIDDEN = QColor("#3a7c54");
QColor Color::HOVER_HEADER = QColor("#1a1c23");
QColor Color::FADED_BORDER = QColor("#3d5546");
QColor Color::FADED_TEXT = QColor("#55715f");
QColor Color::BORDER = QColor("#3a4050");
QColor Color::HOVER = QColor("#343945");
QColor Color::SOFT = QColor("#23262f");
QColor Color::PRESSED = QColor("#2b2f3a");
QColor Color::ALTERNATE = QColor("#1e2027");
QColor Color::PREVIEW = QColor("#101116");
QColor Color::NAV_TEXT = QColor("#b8c2cc");
QColor Color::BUTTON_TEXT = QColor("#d6dde3");
QColor Color::MUTED = QColor("#8b93a1");
QColor Color::FAINT = QColor("#5c6270");

double Color::contrast(const QColor &first, const QColor &second) {
    auto luminance = [](const QColor &c) {
        auto linear = [](double v) { return v <= 0.04045 ? v / 12.92 : std::pow((v + 0.055) / 1.055, 2.4); };
        return 0.2126 * linear(c.redF()) + 0.7152 * linear(c.greenF()) + 0.0722 * linear(c.blueF());
    };
    const double a = luminance(first), b = luminance(second);
    return (std::max(a, b) + 0.05) / (std::min(a, b) + 0.05);
}

static QColor mix(const QColor &a, const QColor &b, double share) {
    return QColor::fromRgbF(a.redF() + (b.redF() - a.redF()) * share, a.greenF() + (b.greenF() - a.greenF()) * share,
                            a.blueF() + (b.blueF() - a.blueF()) * share);
}

void Color::load(bool light, const QColor &accent) {
    const bool standard = !accent.isValid() || accent.rgb() == DEFAULT_ACCENT.rgb();
    // The default look stays exactly as it is.
    if (!light && standard) {
        return;
    }
    if (light) {
        DARK = QColor("#f4f5f7");
        BLACK = QColor("#ffffff");
        STRONG = QColor("#1b1e24");
        BORDER = QColor("#c9ced6");
        HOVER = QColor("#e4e7ec");
        SOFT = QColor("#eef0f3");
        PRESSED = QColor("#d9dde3");
        ALTERNATE = QColor("#eef0f3");
        PREVIEW = QColor("#dfe2e7");
        NAV_TEXT = QColor("#3f4752");
        BUTTON_TEXT = QColor("#2b313a");
        MUTED = QColor("#606875");
        FAINT = QColor("#9aa1ac");
    }
    // A picked color that would be hard to read on the panels is made lighter or darker until
    // it can be read, keeping its hue.
    MAIN = (standard ? DEFAULT_ACCENT : accent).toRgb();
    MAIN.setAlpha(255);
    for (int step = 0; step < 50 && contrast(MAIN, DARK) < 3.2; step++) {
        float h, s, l;
        MAIN.getHslF(&h, &s, &l);
        l = std::clamp(l + (light ? -0.02f : 0.02f), 0.0f, 1.0f);
        MAIN = QColor::fromHslF(std::max(h, 0.0f), s, l);
    }
    // Text on the accent: white, tinted a little, unless dark text reads clearly better.
    const QColor pale = light ? QColor("#ffffff") : QColor::fromHslF(std::max(MAIN.hslHueF(), 0.0f), MAIN.hslSaturationF() * 0.8, 0.96);
    const QColor ink("#14161b");
    LIGHT = contrast(pale, MAIN) >= 2.8 || contrast(pale, MAIN) >= contrast(ink, MAIN) ? pale : ink;
    if (!light) {
        STRONG = QColor::fromHslF(std::max(MAIN.hslHueF(), 0.0f), MAIN.hslSaturationF() * 0.8, 0.95);
    }
    HIDDEN = mix(MAIN, light ? QColor("#8a909a") : DARK, 0.3);
    HOVER_HEADER = light ? MAIN.darker(112) : BLACK;
    FADED_BORDER = mix(MAIN, DARK, 0.6);
    FADED_TEXT = mix(MAIN, DARK, 0.4);
}
