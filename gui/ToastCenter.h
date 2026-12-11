#ifndef GUI_TOASTCENTER_H
#define GUI_TOASTCENTER_H

#include "Draw.h"
#include "Palette.h"
#include "FontBank.h"
#include "Easing.h"

enum class ToastKind { Info, Success, Error };

class ToastCenter {
private:
    static const int MAX_TOASTS = 4;

    struct Toast {
        std::string message;
        ToastKind kind = ToastKind::Info;
        float age = 0.0f;
        float life = 0.0f;
        bool active = false;
    };

    Toast toasts[MAX_TOASTS];
    int next;

public:
    ToastCenter() : next(0) {}

    void push(const std::string& message, ToastKind kind) {
        Toast& t = toasts[next];
        t.message = message;
        t.kind = kind;
        t.age = 0.0f;
        t.life = kind == ToastKind::Error ? 5.0f : 3.2f;
        t.active = true;
        next = (next + 1) % MAX_TOASTS;
    }

    void info(const std::string& m) { push(m, ToastKind::Info); }
    void success(const std::string& m) { push(m, ToastKind::Success); }
    void error(const std::string& m) { push(m, ToastKind::Error); }

    void update(float dt) {
        for (int i = 0; i < MAX_TOASTS; ++i) {
            if (!toasts[i].active) continue;
            toasts[i].age += dt;
            if (toasts[i].age > toasts[i].life) toasts[i].active = false;
        }
    }

    void draw(sf::RenderTarget& t, const Palette& pal, const FontBank& fonts, sf::Vector2f canvas) const {
        float y = canvas.y - 70.0f;
        for (int pass = 0; pass < MAX_TOASTS; ++pass) {
            int idx = (next - 1 - pass + MAX_TOASTS * 2) % MAX_TOASTS;
            const Toast& ts = toasts[idx];
            if (!ts.active) continue;

            float in = Easing::outBack(ts.age / 0.45f);
            float out = Easing::clamp01((ts.life - ts.age) / 0.35f);
            float w = Draw::measure(fonts.bold(), ts.message, 28) + 140.0f;
            if (w < 520.0f) w = 520.0f;
            if (w > 1400.0f) w = 1400.0f;
            float h = 92.0f;
            float x = canvas.x - 60.0f - w + (1.0f - in) * (w + 80.0f);
            y -= h + 18.0f;

            sf::Color tone = pal.accent;
            if (ts.kind == ToastKind::Success) tone = pal.good;
            if (ts.kind == ToastKind::Error) tone = pal.bad;

            float saved = Draw::alphaScale();
            Draw::alphaScale() = saved * out;
            Draw::shadow(t, {x, y}, {w, h}, 22.0f, pal.shadow, 1.1f);
            Draw::rounded(t, {x, y}, {w, h}, 22.0f, pal.panel, tone, 3.0f);
            Draw::rounded(t, {x + 18.0f, y + 18.0f}, {8.0f, h - 36.0f}, 4.0f, tone);
            Draw::text(t, fonts.bold(), ts.message, 28, {x + 50.0f, y + h / 2.0f}, pal.text, Align::Left, w - 80.0f);
            Draw::alphaScale() = saved;
        }
    }
};

#endif
