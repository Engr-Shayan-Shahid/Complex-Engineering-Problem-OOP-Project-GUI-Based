#ifndef GUI_PALETTE_H
#define GUI_PALETTE_H

#include <SFML/Graphics.hpp>

struct Palette {
    sf::Color bg;
    sf::Color sidebar;
    sf::Color panel;
    sf::Color panelAlt;
    sf::Color text;
    sf::Color textDim;
    sf::Color accent;
    sf::Color accentSoft;
    sf::Color line;
    sf::Color good;
    sf::Color warn;
    sf::Color bad;
    sf::Color onAccent;
    sf::Color shadow;

    static sf::Color mixColor(const sf::Color& a, const sf::Color& b, float t) {
        auto ch = [t](std::uint8_t x, std::uint8_t y) {
            return static_cast<std::uint8_t>(x + (y - x) * t);
        };
        return sf::Color(ch(a.r, b.r), ch(a.g, b.g), ch(a.b, b.b), ch(a.a, b.a));
    }

    static Palette dark() {
        Palette p;
        p.bg = sf::Color(8, 20, 42);
        p.sidebar = sf::Color(11, 28, 58);
        p.panel = sf::Color(16, 37, 76);
        p.panelAlt = sf::Color(22, 49, 98);
        p.text = sf::Color(255, 255, 255);
        p.textDim = sf::Color(146, 170, 207);
        p.accent = sf::Color(47, 128, 255);
        p.accentSoft = sf::Color(94, 173, 255);
        p.line = sf::Color(38, 66, 120);
        p.good = sf::Color(72, 222, 170);
        p.warn = sf::Color(255, 190, 90);
        p.bad = sf::Color(255, 100, 125);
        p.onAccent = sf::Color(255, 255, 255);
        p.shadow = sf::Color(0, 6, 20);
        return p;
    }

    static Palette light() {
        Palette p;
        p.bg = sf::Color(235, 243, 255);
        p.sidebar = sf::Color(255, 255, 255);
        p.panel = sf::Color(255, 255, 255);
        p.panelAlt = sf::Color(226, 237, 255);
        p.text = sf::Color(10, 28, 61);
        p.textDim = sf::Color(88, 112, 150);
        p.accent = sf::Color(30, 104, 245);
        p.accentSoft = sf::Color(86, 155, 255);
        p.line = sf::Color(200, 216, 243);
        p.good = sf::Color(18, 170, 120);
        p.warn = sf::Color(226, 140, 20);
        p.bad = sf::Color(226, 60, 90);
        p.onAccent = sf::Color(255, 255, 255);
        p.shadow = sf::Color(40, 80, 150);
        return p;
    }

    static Palette mix(const Palette& a, const Palette& b, float t) {
        Palette p;
        p.bg = mixColor(a.bg, b.bg, t);
        p.sidebar = mixColor(a.sidebar, b.sidebar, t);
        p.panel = mixColor(a.panel, b.panel, t);
        p.panelAlt = mixColor(a.panelAlt, b.panelAlt, t);
        p.text = mixColor(a.text, b.text, t);
        p.textDim = mixColor(a.textDim, b.textDim, t);
        p.accent = mixColor(a.accent, b.accent, t);
        p.accentSoft = mixColor(a.accentSoft, b.accentSoft, t);
        p.line = mixColor(a.line, b.line, t);
        p.good = mixColor(a.good, b.good, t);
        p.warn = mixColor(a.warn, b.warn, t);
        p.bad = mixColor(a.bad, b.bad, t);
        p.onAccent = mixColor(a.onAccent, b.onAccent, t);
        p.shadow = mixColor(a.shadow, b.shadow, t);
        return p;
    }
};

#endif
