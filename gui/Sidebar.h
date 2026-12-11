#ifndef GUI_SIDEBAR_H
#define GUI_SIDEBAR_H

#include "Screen.h"
#include "Toggle.h"

class Sidebar {
private:
    static const int ITEMS = 4;

    Context& ctx;
    std::string labels[ITEMS];
    AnimatedValue hover[ITEMS];
    AnimatedValue marker;
    Toggle themeToggle;
    int selected;
    float pulseClock;

    sf::Vector2f itemPos(int i) const { return {24.0f, 250.0f + i * 100.0f}; }
    sf::Vector2f itemSize() const { return {Layout::SIDEBAR_W - 48.0f, 84.0f}; }

    void drawIcon(sf::RenderTarget& t, int i, sf::Vector2f c, const sf::Color& color) const {
        if (i == 0) Icons::grid(t, c, 34.0f, color);
        else if (i == 1) Icons::house(t, c, 36.0f, color);
        else if (i == 2) Icons::bolt(t, c, 40.0f, color);
        else Icons::database(t, c, 32.0f, color);
    }

public:
    explicit Sidebar(Context& context)
        : ctx(context), marker(0.0f, 14.0f), selected(0), pulseClock(0.0f) {
        labels[0] = "Dashboard";
        labels[1] = "Rooms";
        labels[2] = "Optimize";
        labels[3] = "Data";
        for (int i = 0; i < ITEMS; ++i) hover[i] = AnimatedValue(0.0f, 14.0f);
        themeToggle.setPos({Layout::SIDEBAR_W - 24.0f - 100.0f - 20.0f, Layout::CANVAS_H - 120.0f});
        themeToggle.setValue(false, false);
    }

    int current() const { return selected; }
    void select(int i) { selected = i; marker.set(static_cast<float>(i)); }

    void update(float dt, const Pointer& ptr) {
        pulseClock += dt;
        marker.update(dt);
        for (int i = 0; i < ITEMS; ++i) {
            sf::Vector2f p = itemPos(i);
            hover[i].set(Draw::inside(ptr.pos, p, itemSize()) ? 1.0f : 0.0f);
            hover[i].update(dt);
        }
        themeToggle.update(dt, ptr);
    }

    int handle(const Input& in, bool& themeChanged) {
        themeChanged = false;
        if (themeToggle.handle(in)) themeChanged = true;
        if (in.leftPressed) {
            for (int i = 0; i < ITEMS; ++i) {
                if (Draw::inside(in.mouse, itemPos(i), itemSize())) return i;
            }
        }
        return -1;
    }

    void draw(sf::RenderTarget& t) const {
        const Palette& p = ctx.pal();
        Draw::rect(t, {0, 0}, {Layout::SIDEBAR_W, Layout::CANVAS_H}, p.sidebar);
        Draw::rect(t, {Layout::SIDEBAR_W - 2.0f, 0}, {2.0f, Layout::CANVAS_H}, p.line);

        Draw::glow(t, {70.0f, 100.0f}, 56.0f, p.accent, 0.55f + 0.2f * std::sin(pulseClock * 2.0f));
        Draw::rounded(t, {30.0f, 60.0f}, {80.0f, 80.0f}, 24.0f, p.accent);
        Draw::gradientV(t, {34.0f, 62.0f}, {72.0f, 76.0f}, sf::Color(255, 255, 255, 60), sf::Color(255, 255, 255, 0));
        Icons::bolt(t, {70.0f, 100.0f}, 50.0f, p.onAccent);
        Draw::text(t, ctx.fonts.bold(), "Smart Building", 28, {128.0f, 86.0f}, p.text, Align::Left, 240.0f);
        Draw::text(t, ctx.fonts.regular(), "Energy Manager", 24, {128.0f, 124.0f}, p.textDim, Align::Left, 240.0f);

        sf::Vector2f first = itemPos(0);
        float my = first.y + marker.get() * 100.0f;
        Draw::rounded(t, {first.x, my}, itemSize(), 24.0f, p.accent);
        Draw::gradientV(t, {first.x + 6.0f, my + 3.0f}, {itemSize().x - 12.0f, itemSize().y - 6.0f},
                        sf::Color(255, 255, 255, 46), sf::Color(255, 255, 255, 0));

        for (int i = 0; i < ITEMS; ++i) {
            sf::Vector2f ip = itemPos(i);
            float h = hover[i].get();
            float closeness = 1.0f - Easing::clamp01(std::fabs(marker.get() - i));
            sf::Color base = Palette::mixColor(p.textDim, p.text, h);
            sf::Color col = Palette::mixColor(base, p.onAccent, closeness);
            if (h > 0.01f && closeness < 0.5f) {
                sf::Color hl = p.panelAlt;
                hl.a = static_cast<std::uint8_t>(255 * h * (1.0f - closeness));
                Draw::rounded(t, ip, itemSize(), 24.0f, hl);
            }
            float nudge = h * 6.0f;
            drawIcon(t, i, {ip.x + 56.0f + nudge, ip.y + 42.0f}, col);
            Draw::text(t, ctx.fonts.bold(), labels[i], 33, {ip.x + 112.0f + nudge, ip.y + 42.0f}, col);
        }

        Draw::line(t, {40.0f, Layout::CANVAS_H - 250.0f}, {Layout::SIDEBAR_W - 40.0f, Layout::CANVAS_H - 250.0f}, 2.0f,
                   p.line);
        if (ctx.model.hasBuilding()) {
            BuildingStats s = ctx.model.stats();
            Draw::text(t, ctx.fonts.regular(), "Live load", 25, {44.0f, Layout::CANVAS_H - 205.0f}, p.textDim);
            Draw::text(t, ctx.fonts.bold(), Format::watts(s.powerW), 40, {44.0f, Layout::CANVAS_H - 160.0f}, p.text,
                       Align::Left, Layout::SIDEBAR_W - 88.0f);
        } else {
            Draw::text(t, ctx.fonts.regular(), "No building loaded", 25, {44.0f, Layout::CANVAS_H - 180.0f}, p.textDim);
        }

        float ty = Layout::CANVAS_H - 120.0f;
        sf::Vector2f tp(24.0f + 20.0f, ty + 26.0f);
        if (ctx.theme.isDark()) Icons::moon(t, {tp.x + 8.0f, tp.y}, 40.0f, p.textDim, p.sidebar);
        else Icons::sun(t, {tp.x + 8.0f, tp.y}, 40.0f, p.warn);
        Draw::text(t, ctx.fonts.regular(), ctx.theme.isDark() ? "Dark" : "Light", 26, {tp.x + 50.0f, tp.y}, p.textDim);
        themeToggle.draw(t, p);
    }
};

#endif
