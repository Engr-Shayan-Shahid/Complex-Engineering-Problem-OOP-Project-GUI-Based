#ifndef GUI_BUTTON_H
#define GUI_BUTTON_H

#include "Draw.h"
#include "Input.h"
#include "Palette.h"
#include "FontBank.h"
#include "AnimatedValue.h"

enum class ButtonStyle { Primary, Ghost, Danger };

class Button {
private:
    sf::Vector2f pos;
    sf::Vector2f size;
    std::string label;
    ButtonStyle style;
    unsigned fontSize;
    bool enabled;
    bool pressedInside;
    AnimatedValue hover;
    AnimatedValue press;
    float pulse;

public:
    Button()
        : pos(0, 0), size(200, 70), label(""), style(ButtonStyle::Primary), fontSize(28), enabled(true),
          pressedInside(false), hover(0.0f, 14.0f), press(0.0f, 24.0f), pulse(1.0f) {
    }

    Button(const std::string& label, ButtonStyle style, unsigned fontSize = 28)
        : Button() {
        this->label = label;
        this->style = style;
        this->fontSize = fontSize;
    }

    void setRect(sf::Vector2f p, sf::Vector2f s) {
        pos = p;
        size = s;
    }

    void setLabel(const std::string& text) { label = text; }
    void setEnabled(bool value) { enabled = value; }
    void setStyle(ButtonStyle s) { style = s; }
    bool isEnabled() const { return enabled; }
    bool contains(sf::Vector2f p) const { return Draw::inside(p, pos, size); }
    sf::Vector2f getPos() const { return pos; }
    sf::Vector2f getSize() const { return size; }

    void update(float dt, const Pointer& ptr) {
        bool over = enabled && contains(ptr.pos);
        hover.set(over ? 1.0f : 0.0f);
        hover.update(dt);
        press.update(dt);
        if (pulse < 1.0f) pulse += dt * 2.4f;
    }

    bool handle(const Input& in) {
        if (!enabled) return false;
        if (in.leftPressed && contains(in.mouse)) {
            pressedInside = true;
            press.set(1.0f);
        }
        if (in.leftReleased) {
            bool fired = pressedInside && contains(in.mouse);
            pressedInside = false;
            press.set(0.0f);
            if (fired) {
                pulse = 0.0f;
                return true;
            }
        }
        return false;
    }

    void draw(sf::RenderTarget& t, const Palette& pal, const FontBank& fonts) const {
        float scale = 1.0f - 0.035f * press.get();
        sf::Vector2f s(size.x * scale, size.y * scale);
        sf::Vector2f p(pos.x + (size.x - s.x) / 2.0f, pos.y + (size.y - s.y) / 2.0f);
        float h = hover.get();
        float radius = s.y * 0.32f;

        sf::Color base = pal.accent;
        sf::Color textColor = pal.onAccent;
        if (style == ButtonStyle::Danger) base = pal.bad;
        if (style == ButtonStyle::Ghost) textColor = pal.text;

        if (pulse < 1.0f && style != ButtonStyle::Ghost) {
            float grow = pulse * 30.0f;
            sf::Color pc = base;
            pc.a = static_cast<std::uint8_t>(150 * (1.0f - pulse));
            Draw::rounded(t, {p.x - grow, p.y - grow}, {s.x + grow * 2, s.y + grow * 2}, radius + grow,
                          sf::Color::Transparent, pc, 4.0f);
        }

        if (!enabled) {
            Draw::rounded(t, p, s, radius, Palette::mixColor(pal.panelAlt, pal.line, 0.4f));
            Draw::text(t, fonts.bold(), label, fontSize, {p.x + s.x / 2, p.y + s.y / 2}, pal.textDim, Align::Center);
            return;
        }

        if (style == ButtonStyle::Ghost) {
            sf::Color fill = Palette::mixColor(pal.panelAlt, pal.accent, h * 0.22f);
            Draw::rounded(t, p, s, radius, fill, Palette::mixColor(pal.line, pal.accent, h), 2.5f);
            Draw::text(t, fonts.bold(), label, fontSize, {p.x + s.x / 2, p.y + s.y / 2},
                       Palette::mixColor(pal.text, pal.accentSoft, h), Align::Center, s.x - 24.0f);
            return;
        }

        Draw::shadow(t, p, s, radius, pal.accent, 0.5f + h * 0.7f);
        sf::Color top = Palette::mixColor(base, sf::Color(255, 255, 255), 0.18f + 0.12f * h);
        sf::Color bottom = Palette::mixColor(base, sf::Color(0, 0, 0), 0.12f - 0.1f * h);
        Draw::rounded(t, p, s, radius, base);
        Draw::gradientV(t, {p.x + radius * 0.5f, p.y + 2.0f}, {s.x - radius, s.y - 4.0f},
                        sf::Color(top.r, top.g, top.b, 70), sf::Color(bottom.r, bottom.g, bottom.b, 0));
        Draw::text(t, fonts.bold(), label, fontSize, {p.x + s.x / 2, p.y + s.y / 2}, textColor, Align::Center,
                   s.x - 24.0f);
    }
};

#endif
