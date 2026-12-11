#ifndef GUI_SLIDER_H
#define GUI_SLIDER_H

#include "Draw.h"
#include "Input.h"
#include "Palette.h"
#include "AnimatedValue.h"

class Slider {
private:
    sf::Vector2f pos;
    float width;
    double minValue;
    double maxValue;
    double step;
    double value;
    bool dragging;
    AnimatedValue fill;
    AnimatedValue hover;

    double snapped(double raw) const {
        double s = step > 0.0 ? step : 1.0;
        double n = (raw - minValue) / s + 0.5;
        double v = minValue + static_cast<long long>(n) * s;
        if (v < minValue) v = minValue;
        if (v > maxValue) v = maxValue;
        return v;
    }

    float fraction() const {
        if (maxValue <= minValue) return 0.0f;
        return static_cast<float>((value - minValue) / (maxValue - minValue));
    }

    bool onTrack(sf::Vector2f p) const {
        return p.x >= pos.x - 14.0f && p.x <= pos.x + width + 14.0f && p.y >= pos.y - 22.0f && p.y <= pos.y + 22.0f;
    }

public:
    Slider()
        : pos(0, 0), width(300), minValue(0), maxValue(100), step(1), value(0), dragging(false),
          fill(0.0f, 18.0f), hover(0.0f, 14.0f) {
    }

    void setRange(double lo, double hi, double stepSize) {
        minValue = lo;
        maxValue = hi;
        step = stepSize;
    }

    void setGeometry(sf::Vector2f p, float w) {
        pos = p;
        width = w;
    }

    void setValue(double v, bool animate = true) {
        value = snapped(v);
        if (animate) fill.set(fraction());
        else fill.snap(fraction());
    }

    double getValue() const { return value; }
    bool isDragging() const { return dragging; }

    void handle(const Input& in) {
        if (in.leftPressed && onTrack(in.mouse)) dragging = true;
    }

    bool update(float dt, const Pointer& ptr) {
        bool changed = false;
        if (!ptr.down) dragging = false;
        if (dragging) {
            float f = (ptr.pos.x - pos.x) / width;
            if (f < 0.0f) f = 0.0f;
            if (f > 1.0f) f = 1.0f;
            double nv = snapped(minValue + f * (maxValue - minValue));
            if (nv != value) {
                value = nv;
                changed = true;
            }
            fill.set(f);
        } else {
            fill.set(fraction());
        }
        hover.set((dragging || onTrack(ptr.pos)) ? 1.0f : 0.0f);
        hover.update(dt);
        fill.update(dt);
        return changed;
    }

    void draw(sf::RenderTarget& t, const Palette& pal) const {
        float h = 10.0f;
        Draw::rounded(t, {pos.x, pos.y - h / 2}, {width, h}, h / 2, pal.line);
        float fw = width * fill.get();
        if (fw > 1.0f) {
            Draw::rounded(t, {pos.x, pos.y - h / 2}, {fw, h}, h / 2, pal.accent);
        }
        float kr = 15.0f + hover.get() * 4.0f;
        Draw::glow(t, {pos.x + fw, pos.y}, kr + 6.0f, pal.accent, hover.get());
        Draw::circle(t, {pos.x + fw, pos.y}, kr, sf::Color(255, 255, 255), pal.accent, 5.0f);
    }
};

#endif
