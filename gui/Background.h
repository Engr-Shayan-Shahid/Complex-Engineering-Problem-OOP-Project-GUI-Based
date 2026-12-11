#ifndef GUI_BACKGROUND_H
#define GUI_BACKGROUND_H

#include "Draw.h"
#include "Palette.h"
#include "Layout.h"

class Background {
private:
    static const int ORBS = 5;

    float clock;
    float baseX[ORBS];
    float baseY[ORBS];
    float radius[ORBS];
    float speed[ORBS];
    float phase[ORBS];

public:
    Background() : clock(0.0f) {
        float bx[ORBS] = {0.18f, 0.82f, 0.55f, 0.95f, 0.35f};
        float by[ORBS] = {0.20f, 0.15f, 0.85f, 0.70f, 0.60f};
        float rr[ORBS] = {520.0f, 440.0f, 560.0f, 380.0f, 340.0f};
        float sp[ORBS] = {0.11f, 0.14f, 0.09f, 0.16f, 0.12f};
        for (int i = 0; i < ORBS; ++i) {
            baseX[i] = bx[i] * Layout::CANVAS_W;
            baseY[i] = by[i] * Layout::CANVAS_H;
            radius[i] = rr[i];
            speed[i] = sp[i];
            phase[i] = i * 1.7f;
        }
    }

    void update(float dt) { clock += dt; }

    void draw(sf::RenderTarget& t, const Palette& pal, float lightness) const {
        Draw::rect(t, {0, 0}, {Layout::CANVAS_W, Layout::CANVAS_H}, pal.bg);
        float strength = 0.34f - 0.16f * lightness;
        for (int i = 0; i < ORBS; ++i) {
            float x = baseX[i] + std::cos(clock * speed[i] + phase[i]) * 150.0f;
            float y = baseY[i] + std::sin(clock * speed[i] * 1.3f + phase[i]) * 110.0f;
            sf::Color c = i % 2 == 0 ? pal.accent : pal.accentSoft;
            c.a = 255;
            Draw::glow(t, {x, y}, radius[i], c, strength);
        }
    }
};

#endif
