#ifndef GUI_DEVICEART_H
#define GUI_DEVICEART_H

#include "Draw.h"
#include "Palette.h"

class DeviceArt {
private:
    static const int SLOTS = 256;

    float spin[SLOTS];
    long stamp[SLOTS];
    long frame;
    float dt;
    float clock;

    float advance(int id, float degPerSec) {
        int k = ((id % SLOTS) + SLOTS) % SLOTS;
        if (stamp[k] != frame) {
            spin[k] += degPerSec * dt;
            if (spin[k] > 36000.0f) spin[k] -= 36000.0f;
            stamp[k] = frame;
        }
        return spin[k];
    }

    void drawBulb(sf::RenderTarget& t, const Palette& pal, sf::Vector2f c, float s, bool on, float level) {
        sf::Color glass = on ? Palette::mixColor(pal.accentSoft, sf::Color(255, 255, 255), 0.55f) : pal.line;
        if (on) {
            float pulse = 0.85f + 0.15f * std::sin(clock * 3.0f);
            sf::Color g = pal.accentSoft;
            g.a = 255;
            Draw::glow(t, {c.x, c.y - s * 0.08f}, s * (0.42f + 0.28f * level) * pulse, g, 0.45f + 0.5f * level);
        }
        Draw::circle(t, {c.x, c.y - s * 0.1f}, s * 0.3f, glass);
        Draw::rounded(t, {c.x - s * 0.14f, c.y + s * 0.14f}, {s * 0.28f, s * 0.26f}, s * 0.05f,
                      Palette::mixColor(pal.textDim, pal.line, 0.3f));
        Draw::line(t, {c.x - s * 0.1f, c.y + s * 0.24f}, {c.x + s * 0.1f, c.y + s * 0.24f}, s * 0.035f, pal.panel);
        Draw::line(t, {c.x - s * 0.1f, c.y + s * 0.32f}, {c.x + s * 0.1f, c.y + s * 0.32f}, s * 0.035f, pal.panel);
        if (on) {
            for (int i = 0; i < 7; ++i) {
                float a = (-160.0f + i * 22.0f) * 3.14159265f / 180.0f;
                float r0 = s * 0.38f;
                float r1 = s * (0.46f + 0.1f * level);
                sf::Color rc = pal.accentSoft;
                rc.a = static_cast<std::uint8_t>(120 + 100 * level);
                Draw::line(t, {c.x + std::cos(a) * r0, c.y - s * 0.1f + std::sin(a) * r0},
                           {c.x + std::cos(a) * r1, c.y - s * 0.1f + std::sin(a) * r1}, s * 0.03f, rc);
            }
        }
    }

    void drawFan(sf::RenderTarget& t, const Palette& pal, sf::Vector2f c, float s, bool on, int id, int speed) {
        float rate = on ? (speed == 1 ? 240.0f : (speed == 2 ? 560.0f : 980.0f)) : 0.0f;
        float angle = advance(id, rate);
        Draw::circle(t, c, s * 0.44f, sf::Color::Transparent, on ? pal.accentSoft : pal.line, s * 0.04f);
        for (int b = 0; b < 3; ++b) {
            float a = (angle + b * 120.0f) * 3.14159265f / 180.0f;
            sf::ConvexShape blade;
            const int n = 14;
            blade.setPointCount(n);
            for (int i = 0; i < n; ++i) {
                float u = 6.2831853f * i / n;
                float ex = std::cos(u) * s * 0.17f + s * 0.2f;
                float ey = std::sin(u) * s * 0.075f;
                float rx = ex * std::cos(a) - ey * std::sin(a);
                float ry = ex * std::sin(a) + ey * std::cos(a);
                blade.setPoint(static_cast<std::size_t>(i), {c.x + rx, c.y + ry});
            }
            blade.setFillColor(Draw::tint(on ? pal.accentSoft : Palette::mixColor(pal.line, pal.textDim, 0.4f)));
            t.draw(blade);
        }
        Draw::circle(t, c, s * 0.07f, on ? pal.accent : pal.textDim);
    }

    void drawAc(sf::RenderTarget& t, const Palette& pal, sf::Vector2f c, float s, bool on) {
        sf::Color body = Palette::mixColor(pal.panelAlt, pal.text, 0.12f);
        Draw::rounded(t, {c.x - s * 0.46f, c.y - s * 0.3f}, {s * 0.92f, s * 0.38f}, s * 0.08f, body,
                      on ? pal.accentSoft : pal.line, s * 0.025f);
        for (int i = 0; i < 3; ++i) {
            Draw::line(t, {c.x - s * 0.34f, c.y - s * 0.16f + i * s * 0.07f},
                       {c.x + s * 0.2f, c.y - s * 0.16f + i * s * 0.07f}, s * 0.02f, on ? pal.accentSoft : pal.line);
        }
        Draw::circle(t, {c.x + s * 0.34f, c.y - s * 0.13f}, s * 0.03f, on ? pal.good : pal.textDim);
        if (on) {
            for (int i = 0; i < 3; ++i) {
                float ph = std::fmod(clock * 0.9f + i * 0.33f, 1.0f);
                sf::Color wc = pal.accentSoft;
                wc.a = static_cast<std::uint8_t>(190 * (1.0f - ph));
                float y = c.y + s * 0.14f + ph * s * 0.3f;
                for (int k = -1; k <= 1; ++k) {
                    float x = c.x + k * s * 0.22f;
                    Draw::line(t, {x - s * 0.08f, y}, {x, y + s * 0.04f}, s * 0.025f, wc);
                    Draw::line(t, {x, y + s * 0.04f}, {x + s * 0.08f, y}, s * 0.025f, wc);
                }
            }
        }
    }

    void drawHeater(sf::RenderTarget& t, const Palette& pal, sf::Vector2f c, float s, bool on) {
        Draw::rounded(t, {c.x - s * 0.34f, c.y - s * 0.38f}, {s * 0.68f, s * 0.76f}, s * 0.1f,
                      Palette::mixColor(pal.panelAlt, pal.text, 0.1f), on ? pal.warn : pal.line, s * 0.025f);
        for (int i = 0; i < 4; ++i) {
            float x = c.x - s * 0.21f + i * s * 0.14f;
            float pulse = on ? 0.55f + 0.45f * std::sin(clock * 3.2f + i * 0.9f) : 0.0f;
            sf::Color coil = on ? Palette::mixColor(pal.warn, sf::Color(255, 255, 255), 0.25f * pulse) : pal.line;
            if (on) {
                sf::Color gl = pal.warn;
                gl.a = static_cast<std::uint8_t>(60 + 80 * pulse);
                Draw::rounded(t, {x - s * 0.05f, c.y - s * 0.3f}, {s * 0.1f, s * 0.6f}, s * 0.05f, gl);
            }
            Draw::rounded(t, {x - s * 0.025f, c.y - s * 0.26f}, {s * 0.05f, s * 0.52f}, s * 0.025f, coil);
        }
        Draw::rect(t, {c.x - s * 0.24f, c.y + s * 0.38f}, {s * 0.08f, s * 0.07f}, pal.textDim);
        Draw::rect(t, {c.x + s * 0.16f, c.y + s * 0.38f}, {s * 0.08f, s * 0.07f}, pal.textDim);
    }

public:
    DeviceArt() : frame(0), dt(0.0f), clock(0.0f) {
        for (int i = 0; i < SLOTS; ++i) {
            spin[i] = 0.0f;
            stamp[i] = -1;
        }
    }

    void tick(float step) {
        dt = step;
        clock += step;
        ++frame;
    }

    float time() const { return clock; }

    void draw(sf::RenderTarget& t, const Palette& pal, int type, sf::Vector2f c, float size, bool on, int id,
              double setting) {
        if (type == 0) drawBulb(t, pal, c, size, on, static_cast<float>(setting / 100.0));
        else if (type == 1) drawFan(t, pal, c, size, on, id, static_cast<int>(setting));
        else if (type == 2) drawAc(t, pal, c, size, on);
        else drawHeater(t, pal, c, size, on);
    }
};

#endif
