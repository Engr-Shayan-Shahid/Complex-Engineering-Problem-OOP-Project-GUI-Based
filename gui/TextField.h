#ifndef GUI_TEXTFIELD_H
#define GUI_TEXTFIELD_H

#include "Draw.h"
#include "Input.h"
#include "Palette.h"
#include "FontBank.h"
#include "AnimatedValue.h"

class TextField {
private:
    sf::Vector2f pos;
    sf::Vector2f size;
    std::string text;
    std::string placeholder;
    bool numeric;
    bool focused;
    std::size_t maxLength;
    float blink;
    AnimatedValue focusAnim;

    static void appendUtf8(std::string& out, char32_t c) {
        if (c < 0x80) {
            out += static_cast<char>(c);
        } else if (c < 0x800) {
            out += static_cast<char>(0xC0 | (c >> 6));
            out += static_cast<char>(0x80 | (c & 0x3F));
        }
    }

public:
    TextField()
        : pos(0, 0), size(600, 70), text(""), placeholder(""), numeric(false), focused(false), maxLength(40),
          blink(0.0f), focusAnim(0.0f, 16.0f) {
    }

    void setRect(sf::Vector2f p, sf::Vector2f s) {
        pos = p;
        size = s;
    }

    void configure(const std::string& value, const std::string& hint, bool numericOnly, std::size_t maxLen = 40) {
        text = value;
        placeholder = hint;
        numeric = numericOnly;
        maxLength = maxLen;
        focused = false;
        focusAnim.snap(0.0f);
    }

    void setText(const std::string& value) { text = value; }
    void setHint(const std::string& hint) { placeholder = hint; }
    const std::string& getText() const { return text; }
    void setFocus(bool f) {
        focused = f;
        blink = 0.0f;
    }
    bool hasFocus() const { return focused; }
    bool contains(sf::Vector2f p) const { return Draw::inside(p, pos, size); }

    void update(float dt) {
        blink += dt;
        focusAnim.set(focused ? 1.0f : 0.0f);
        focusAnim.update(dt);
    }

    bool handleClick(const Input& in) {
        if (in.leftPressed) {
            bool hit = contains(in.mouse);
            if (hit != focused) setFocus(hit);
            return hit;
        }
        return false;
    }

    void handleKeys(const Input& in) {
        if (!focused) return;
        if (in.keyBackspace && !text.empty()) {
            text.pop_back();
            blink = 0.0f;
        }
        if (in.typed >= 32 && in.typed != 127 && text.size() < maxLength) {
            if (numeric) {
                bool digit = in.typed >= '0' && in.typed <= '9';
                bool extra = in.typed == '.' || in.typed == '-';
                if (!digit && !extra) return;
            }
            appendUtf8(text, in.typed);
            blink = 0.0f;
        }
    }

    void draw(sf::RenderTarget& t, const Palette& pal, const FontBank& fonts) const {
        float f = focusAnim.get();
        sf::Color border = Palette::mixColor(pal.line, pal.accent, f);
        if (f > 0.02f) {
            sf::Color g = pal.accent;
            g.a = static_cast<std::uint8_t>(50 * f);
            Draw::rounded(t, {pos.x - 6, pos.y - 6}, {size.x + 12, size.y + 12}, 20.0f, g);
        }
        Draw::rounded(t, pos, size, 16.0f, Palette::mixColor(pal.panelAlt, pal.panel, 0.35f), border, 2.5f + f * 1.5f);
        float tx = pos.x + 24.0f;
        float cy = pos.y + size.y / 2.0f;
        if (text.empty()) {
            Draw::text(t, fonts.regular(), placeholder, 28, {tx, cy}, pal.textDim, Align::Left, size.x - 48.0f);
        } else {
            Draw::text(t, fonts.regular(), text, 30, {tx, cy}, pal.text, Align::Left, size.x - 48.0f);
        }
        if (focused && std::fmod(blink, 1.0f) < 0.55f) {
            float w = text.empty() ? 0.0f : Draw::measure(fonts.regular(), text, 30);
            if (w > size.x - 48.0f) w = size.x - 48.0f;
            Draw::rect(t, {tx + w + 3.0f, cy - 18.0f}, {3.0f, 36.0f}, pal.accentSoft);
        }
    }
};

#endif
