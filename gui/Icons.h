#ifndef GUI_ICONS_H
#define GUI_ICONS_H

#include "Draw.h"

class Icons {
public:
    static void bolt(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        sf::ConvexShape b;
        b.setPointCount(6);
        b.setPoint(0, {c.x + 0.10f * s, c.y - 0.50f * s});
        b.setPoint(1, {c.x - 0.28f * s, c.y + 0.06f * s});
        b.setPoint(2, {c.x - 0.02f * s, c.y + 0.06f * s});
        b.setPoint(3, {c.x - 0.12f * s, c.y + 0.50f * s});
        b.setPoint(4, {c.x + 0.30f * s, c.y - 0.12f * s});
        b.setPoint(5, {c.x + 0.04f * s, c.y - 0.12f * s});
        b.setFillColor(Draw::tint(color));
        t.draw(b);
    }

    static void grid(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        float g = s * 0.08f;
        float q = s * 0.42f;
        for (int i = 0; i < 2; ++i) {
            for (int j = 0; j < 2; ++j) {
                Draw::rounded(t, {c.x - s / 2 + i * (q + g * 2), c.y - s / 2 + j * (q + g * 2)}, {q - g, q - g}, s * 0.1f,
                              color);
            }
        }
    }

    static void house(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        sf::ConvexShape roof;
        roof.setPointCount(3);
        roof.setPoint(0, {c.x, c.y - s * 0.5f});
        roof.setPoint(1, {c.x - s * 0.55f, c.y - s * 0.04f});
        roof.setPoint(2, {c.x + s * 0.55f, c.y - s * 0.04f});
        roof.setFillColor(Draw::tint(color));
        t.draw(roof);
        Draw::rounded(t, {c.x - s * 0.37f, c.y - s * 0.04f}, {s * 0.74f, s * 0.54f}, s * 0.06f, color);
    }

    static void database(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        for (int i = 0; i < 3; ++i) {
            Draw::rounded(t, {c.x - s * 0.5f, c.y - s * 0.5f + i * s * 0.36f}, {s, s * 0.26f}, s * 0.13f, color);
        }
    }

    static void sun(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        Draw::circle(t, c, s * 0.24f, color);
        for (int i = 0; i < 8; ++i) {
            float a = i * 3.14159265f / 4.0f;
            Draw::line(t, {c.x + std::cos(a) * s * 0.36f, c.y + std::sin(a) * s * 0.36f},
                       {c.x + std::cos(a) * s * 0.5f, c.y + std::sin(a) * s * 0.5f}, s * 0.07f, color);
        }
    }

    static void moon(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color, const sf::Color& cut) {
        Draw::circle(t, c, s * 0.4f, color);
        Draw::circle(t, {c.x + s * 0.2f, c.y - s * 0.12f}, s * 0.34f, cut);
    }

    static void plus(sf::RenderTarget& t, sf::Vector2f c, float s, float w, const sf::Color& color) {
        Draw::line(t, {c.x - s / 2, c.y}, {c.x + s / 2, c.y}, w, color);
        Draw::line(t, {c.x, c.y - s / 2}, {c.x, c.y + s / 2}, w, color);
    }

    static void cross(sf::RenderTarget& t, sf::Vector2f c, float s, float w, const sf::Color& color) {
        Draw::line(t, {c.x - s / 2, c.y - s / 2}, {c.x + s / 2, c.y + s / 2}, w, color);
        Draw::line(t, {c.x + s / 2, c.y - s / 2}, {c.x - s / 2, c.y + s / 2}, w, color);
    }

    static void minus(sf::RenderTarget& t, sf::Vector2f c, float s, float w, const sf::Color& color) {
        Draw::line(t, {c.x - s / 2, c.y}, {c.x + s / 2, c.y}, w, color);
    }

    static void thermometer(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        Draw::rounded(t, {c.x - s * 0.11f, c.y - s * 0.5f}, {s * 0.22f, s * 0.7f}, s * 0.11f, color);
        Draw::circle(t, {c.x, c.y + s * 0.26f}, s * 0.24f, color);
    }

    static void battery(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        Draw::rounded(t, {c.x - s * 0.5f, c.y - s * 0.26f}, {s * 0.86f, s * 0.52f}, s * 0.1f, color);
        Draw::rounded(t, {c.x + s * 0.38f, c.y - s * 0.12f}, {s * 0.12f, s * 0.24f}, s * 0.04f, color);
        Draw::rounded(t, {c.x - s * 0.42f, c.y - s * 0.18f}, {s * 0.44f, s * 0.36f}, s * 0.05f, sf::Color(0, 0, 0, 80));
    }

    static void chevron(sf::RenderTarget& t, sf::Vector2f c, float s, float w, const sf::Color& color, bool right) {
        float d = right ? 1.0f : -1.0f;
        Draw::line(t, {c.x - d * s * 0.25f, c.y - s * 0.5f}, {c.x + d * s * 0.25f, c.y}, w, color);
        Draw::line(t, {c.x + d * s * 0.25f, c.y}, {c.x - d * s * 0.25f, c.y + s * 0.5f}, w, color);
    }

    static void coin(sf::RenderTarget& t, sf::Vector2f c, float s, const sf::Color& color) {
        Draw::circle(t, c, s * 0.44f, color);
        Draw::circle(t, c, s * 0.28f, sf::Color(0, 0, 0, 0), sf::Color(0, 0, 0, 90), s * 0.05f);
    }

    static void check(sf::RenderTarget& t, sf::Vector2f c, float s, float w, const sf::Color& color) {
        Draw::line(t, {c.x - s * 0.4f, c.y}, {c.x - s * 0.1f, c.y + s * 0.3f}, w, color);
        Draw::line(t, {c.x - s * 0.1f, c.y + s * 0.3f}, {c.x + s * 0.42f, c.y - s * 0.3f}, w, color);
    }
};

#endif
