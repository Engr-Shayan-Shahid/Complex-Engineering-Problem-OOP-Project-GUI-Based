#ifndef GUI_SCREEN_H
#define GUI_SCREEN_H

#include "Context.h"
#include "Layout.h"
#include "Easing.h"
#include "Icons.h"
#include "Format.h"
#include "Input.h"

class RevealScope {
private:
    sf::RenderTarget& target;
    sf::View saved;
    float savedAlpha;

public:
    RevealScope(sf::RenderTarget& t, float progress, float rise = 46.0f)
        : target(t), saved(t.getView()), savedAlpha(Draw::alphaScale()) {
        sf::View moved = saved;
        moved.move({0.0f, -(1.0f - progress) * rise});
        target.setView(moved);
        Draw::alphaScale() = savedAlpha * progress;
    }

    ~RevealScope() {
        target.setView(saved);
        Draw::alphaScale() = savedAlpha;
    }

    RevealScope(const RevealScope&) = delete;
    RevealScope& operator=(const RevealScope&) = delete;
};

class Screen {
protected:
    Context& ctx;
    float enterAge;

    float stagger(int index) const {
        return Easing::outCubic((enterAge - index * 0.07f) / 0.55f);
    }

    void drawCard(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, float radius = 30.0f) const {
        const Palette& p = ctx.pal();
        Draw::shadow(t, pos, size, radius, p.shadow, ctx.theme.isDark() ? 1.0f : 0.55f);
        Draw::rounded(t, pos, size, radius, p.panel, p.line, 1.5f);
    }

    void drawHeader(sf::RenderTarget& t, const std::string& title, const std::string& subtitle) const {
        const Palette& p = ctx.pal();
        float s = stagger(0);
        RevealScope scope(t, s, 30.0f);
        Draw::text(t, ctx.fonts.bold(), title, 64, {Layout::LEFT, 84.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), subtitle, 30, {Layout::LEFT, 142.0f}, p.textDim);

        float x = Layout::RIGHT;
        if (ctx.model.hasBuilding()) {
            drawChip(t, x, 84.0f, Format::fixed(ctx.model.runtime(), 1) + " h runtime", p.panelAlt, p.textDim);
            x -= chipWidth(Format::fixed(ctx.model.runtime(), 1) + " h runtime") + 20.0f;
            if (ctx.model.isOptimized()) {
                drawChip(t, x, 84.0f, "OPTIMIZED", p.accent, p.onAccent);
                x -= chipWidth("OPTIMIZED") + 20.0f;
            }
            drawChip(t, x, 84.0f, ctx.model.current().getBuildingName(), p.panelAlt, p.text);
        }
    }

    float chipWidth(const std::string& label) const {
        return Draw::measure(ctx.fonts.bold(), label, 26) + 56.0f;
    }

    void drawChip(sf::RenderTarget& t, float rightX, float cy, const std::string& label, const sf::Color& fill,
                  const sf::Color& textColor) const {
        float w = chipWidth(label);
        Draw::rounded(t, {rightX - w, cy - 29.0f}, {w, 58.0f}, 29.0f, fill);
        Draw::text(t, ctx.fonts.bold(), label, 26, {rightX - w / 2.0f, cy}, textColor, Align::Center);
    }

    void drawEmpty(sf::RenderTarget& t, const std::string& line1, const std::string& line2) const {
        const Palette& p = ctx.pal();
        float s = stagger(1);
        RevealScope scope(t, s);
        sf::Vector2f pos(Layout::LEFT, Layout::TOP);
        sf::Vector2f size(Layout::WIDTH, Layout::HEIGHT);
        drawCard(t, pos, size);
        sf::Vector2f c(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f - 90.0f);
        Draw::circle(t, c, 110.0f, p.panelAlt);
        Icons::bolt(t, c, 130.0f, p.accent);
        Draw::text(t, ctx.fonts.bold(), line1, 50, {c.x, c.y + 190.0f}, p.text, Align::Center);
        Draw::text(t, ctx.fonts.regular(), line2, 30, {c.x, c.y + 250.0f}, p.textDim, Align::Center);
    }

public:
    explicit Screen(Context& context) : ctx(context), enterAge(0.0f) {}
    virtual ~Screen() {}

    virtual void onEnter() { enterAge = 0.0f; }
    virtual void update(float dt, const Pointer& ptr) = 0;
    virtual void handle(const Input& in) = 0;
    virtual void draw(sf::RenderTarget& t) = 0;

    void advanceEnter(float dt) { enterAge += dt; }
};

#endif
