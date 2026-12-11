#ifndef GUI_TOGGLE_H
#define GUI_TOGGLE_H

#include "Draw.h"
#include "Input.h"
#include "Palette.h"
#include "AnimatedValue.h"

class Toggle {
private:
    sf::Vector2f pos;
    sf::Vector2f size;
    bool value;
    AnimatedValue knob;
    AnimatedValue hover;

public:
    Toggle() : pos(0, 0), size(100, 52), value(false), knob(0.0f, 16.0f), hover(0.0f, 14.0f) {}

    void setPos(sf::Vector2f p) { pos = p; }
    void setSize(sf::Vector2f s) { size = s; }
    sf::Vector2f getSize() const { return size; }

    void setValue(bool v, bool animate = true) {
        value = v;
        if (animate) knob.set(v ? 1.0f : 0.0f);
        else knob.snap(v ? 1.0f : 0.0f);
    }

    bool getValue() const { return value; }
    bool contains(sf::Vector2f p) const { return Draw::inside(p, pos, size); }

    void update(float dt, const Pointer& ptr) {
        hover.set(contains(ptr.pos) ? 1.0f : 0.0f);
        hover.update(dt);
        knob.update(dt);
    }

    bool handle(const Input& in) {
        if (in.leftPressed && contains(in.mouse)) {
            setValue(!value);
            return true;
        }
        return false;
    }

    void draw(sf::RenderTarget& t, const Palette& pal) const {
        float k = knob.get();
        sf::Color track = Palette::mixColor(pal.line, pal.accent, k);
        Draw::rounded(t, pos, size, size.y / 2.0f, track);
        if (k > 0.05f) {
            sf::Color g = pal.accent;
            g.a = static_cast<std::uint8_t>(60 * k);
            Draw::rounded(t, {pos.x - 6, pos.y - 6}, {size.x + 12, size.y + 12}, size.y / 2.0f + 6, g);
        }
        float r = size.y / 2.0f - 6.0f;
        float x = pos.x + 6.0f + r + (size.x - 12.0f - r * 2.0f) * k;
        Draw::circle(t, {x, pos.y + size.y / 2.0f + 2.0f}, r + 2.0f, sf::Color(0, 0, 0, 40));
        Draw::circle(t, {x, pos.y + size.y / 2.0f}, r + hover.get() * 2.0f, sf::Color(255, 255, 255));
    }
};

#endif
