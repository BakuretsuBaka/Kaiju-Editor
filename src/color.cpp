// This file is part of Kaiju Editor, a fork of Kame Editor.
// Copyright (C) 2019 beelzy
//
// Kaiju Editor is free software under the GNU GPL v3 or later.

#include <algorithm>
#include <cmath>

#include "color.h"

const QColor Color::DEFAULT_ACCENT = QColor("#e5484d");
const QColor Color::CLASSIC_GREEN = QColor("#45a463");

QColor Color::MAIN;
QColor Color::DARK;
QColor Color::BLACK;
QColor Color::LIGHT;
QColor Color::STRONG;
QColor Color::HIDDEN;
QColor Color::HOVER_HEADER;
QColor Color::FADED_BORDER;
QColor Color::FADED_TEXT;
QColor Color::BORDER;
QColor Color::HOVER;
QColor Color::SOFT;
QColor Color::PRESSED;
QColor Color::ALTERNATE;
QColor Color::PREVIEW;
QColor Color::NAV_TEXT;
QColor Color::BUTTON_TEXT;
QColor Color::MUTED;
QColor Color::FAINT;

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
    // The classic look: dark with a green accent.
    MAIN = QColor("#45a463");
    DARK = QColor("#262932");
    BLACK = QColor("#1a1c23");
    LIGHT = QColor("#e6ffea");
    STRONG = QColor("#e6ffea");
    HIDDEN = QColor("#3a7c54");
    HOVER_HEADER = QColor("#1a1c23");
    FADED_BORDER = QColor("#3d5546");
    FADED_TEXT = QColor("#55715f");
    BORDER = QColor("#3a4050");
    HOVER = QColor("#343945");
    SOFT = QColor("#23262f");
    PRESSED = QColor("#2b2f3a");
    ALTERNATE = QColor("#1e2027");
    PREVIEW = QColor("#101116");
    NAV_TEXT = QColor("#b8c2cc");
    BUTTON_TEXT = QColor("#d6dde3");
    MUTED = QColor("#8b93a1");
    FAINT = QColor("#5c6270");
    const QColor chosen = accent.isValid() ? accent : DEFAULT_ACCENT;
    if (!light && chosen.rgb() == CLASSIC_GREEN.rgb()) {
        return;
    }
    if (light) {
        DARK = QColor("#e8eaed");
        BLACK = QColor("#f2f3f5");
        STRONG = QColor("#1b1e24");
        BORDER = QColor("#bfc4cc");
        HOVER = QColor("#dadde2");
        SOFT = QColor("#e6e8ec");
        PRESSED = QColor("#cdd1d8");
        ALTERNATE = QColor("#e9ebee");
        PREVIEW = QColor("#d3d6dc");
        NAV_TEXT = QColor("#3a424d");
        BUTTON_TEXT = QColor("#272d36");
        MUTED = QColor("#555d69");
        FAINT = QColor("#8f96a1");
    }
    // A picked color that would be hard to read on the panels is made lighter or darker until
    // it can be read, keeping its hue.
    MAIN = chosen.toRgb();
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

// Fills the colors with the default look before anything is drawn.
static const bool loaded = (Color::load(false, QColor()), true);
