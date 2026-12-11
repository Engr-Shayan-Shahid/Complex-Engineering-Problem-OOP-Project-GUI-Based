#ifndef GUI_OPTIMIZESCREEN_H
#define GUI_OPTIMIZESCREEN_H

#include "Screen.h"
#include "Button.h"

class OptimizeScreen : public Screen {
private:
    static const int MAX_ROOMS = 7;
    static const int MAX_CHANGES = 5;

    struct ChangeLine {
        std::string title;
        std::string detail;
        std::string delta;
    };

    AnimatedValue gaugeBase;
    AnimatedValue gaugeOpt;
    AnimatedValue savedWatts;
    AnimatedValue savedPercent;
    AnimatedValue roomBase[MAX_ROOMS];
    AnimatedValue roomOpt[MAX_ROOMS];
    ChangeLine changes[MAX_CHANGES];
    int changeCount;
    int changeTotal;
    Button runButton;
    Button resetButton;
    Button runtimeButton;
    std::function<void()> onRuntime;

    void collectChanges() {
        changeCount = 0;
        changeTotal = 0;
        if (!ctx.model.isOptimized()) return;
        const Building& now = ctx.model.current();
        const Building& before = ctx.model.baseline();
        for (int r = 0; r < now.getRoomCount() && r < before.getRoomCount(); ++r) {
            const Room& a = before.getRoomAt(r);
            const Room& b = now.getRoomAt(r);
            for (int d = 0; d < b.getDeviceCount() && d < a.getDeviceCount(); ++d) {
                const ElectricalDevice* x = a.getDeviceAt(d);
                const ElectricalDevice* y = b.getDeviceAt(d);
                int type = DeviceKit::typeIndex(y->getDeviceType());
                double sx = DeviceKit::getSetting(x);
                double sy = DeviceKit::getSetting(y);
                bool stateChanged = x->getIsOn() != y->getIsOn();
                bool settingChanged = sx != sy;
                if (!stateChanged && !settingChanged) continue;
                ++changeTotal;
                if (changeCount >= MAX_CHANGES) continue;
                ChangeLine& c = changes[changeCount++];
                c.title = b.getRoomName() + "  ·  " + y->getName();
                if (stateChanged && settingChanged) {
                    c.detail = std::string(y->getIsOn() ? "Switched on" : "Switched off") + ", " + DeviceKit::settingName(type) +
                               " " + Format::fixed(sx, 0) + " → " + Format::fixed(sy, 0) + DeviceKit::settingUnit(type);
                } else if (stateChanged) {
                    c.detail = y->getIsOn() ? "Switched on" : "Switched off";
                } else {
                    c.detail = DeviceKit::settingName(type) + " " + Format::fixed(sx, 0) + " → " + Format::fixed(sy, 0) +
                               DeviceKit::settingUnit(type);
                }
                double diff = y->calculatePower() - x->calculatePower();
                c.delta = (diff <= 0 ? "-" : "+") + Format::fixed(std::fabs(diff), 1) + " W";
            }
        }
    }

    void drawGauge(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size, const std::string& title, float value,
                   float scale, bool active, const std::string& caption, const sf::Color& tone, int slot) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(slot));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), title, 38, {pos.x + 40.0f, pos.y + 54.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), caption, 25, {pos.x + 40.0f, pos.y + 98.0f}, p.textDim, Align::Left, size.x - 80.0f);

        sf::Vector2f c(pos.x + size.x / 2.0f, pos.y + size.y / 2.0f + 70.0f);
        float rOut = 190.0f;
        float rIn = 142.0f;
        Draw::ring(t, c, rIn, rOut, 135.0f, 270.0f, p.panelAlt);
        float f = scale > 0.0f ? value / scale : 0.0f;
        if (f > 1.0f) f = 1.0f;
        if (active && f > 0.003f) {
            Draw::glow(t, c, rOut + 20.0f, tone, 0.18f);
            Draw::ring(t, c, rIn, rOut, 135.0f, 270.0f * f, tone);
            float a = (135.0f + 270.0f * f) * 3.14159265f / 180.0f;
            Draw::circle(t, {c.x + std::cos(a) * (rIn + rOut) / 2.0f, c.y + std::sin(a) * (rIn + rOut) / 2.0f}, 17.0f,
                         sf::Color(255, 255, 255));
        }
        if (active) {
            Draw::textFit(t, ctx.fonts.bold(), Format::grouped(value, 1), 58, {c.x, c.y - 10.0f}, p.text, Align::Center, 270.0f);
            Draw::text(t, ctx.fonts.regular(), "watts", 26, {c.x, c.y + 44.0f}, p.textDim, Align::Center);
        } else {
            Draw::text(t, ctx.fonts.bold(), "--", 62, {c.x, c.y - 10.0f}, p.textDim, Align::Center);
            Draw::text(t, ctx.fonts.regular(), "not run yet", 26, {c.x, c.y + 44.0f}, p.textDim, Align::Center);
        }
    }

    void drawSavings(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(3));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Savings", 38, {pos.x + 40.0f, pos.y + 54.0f}, p.text);
        bool opt = ctx.model.isOptimized();
        Draw::text(t, ctx.fonts.regular(), opt ? "Compared with baseline" : "Run the optimization to see results", 25,
                   {pos.x + 40.0f, pos.y + 98.0f}, p.textDim, Align::Left, size.x - 80.0f);

        Draw::text(t, ctx.fonts.bold(), (opt ? "- " : "") + Format::grouped(savedWatts.get(), 1) + " W", 72,
                   {pos.x + 40.0f, pos.y + 200.0f}, opt ? p.good : p.textDim, Align::Left, size.x - 80.0f);
        Draw::text(t, ctx.fonts.regular(), Format::fixed(savedPercent.get(), 1) + " % lower power draw", 28,
                   {pos.x + 40.0f, pos.y + 262.0f}, p.textDim);

        double hours = ctx.model.runtime();
        double rate = ctx.model.current().getElectricityRatePerKWh();
        double savedKWh = savedWatts.get() / 1000.0 * hours;
        Draw::line(t, {pos.x + 40.0f, pos.y + 306.0f}, {pos.x + size.x - 40.0f, pos.y + 306.0f}, 2.0f, p.line);
        Draw::text(t, ctx.fonts.regular(), "Energy saved", 26, {pos.x + 40.0f, pos.y + 346.0f}, p.textDim);
        Draw::text(t, ctx.fonts.bold(), Format::fixed(savedKWh, 3) + " kWh", 32, {pos.x + size.x - 40.0f, pos.y + 346.0f}, p.text,
                   Align::Right);
        Draw::text(t, ctx.fonts.regular(), "Cost saved", 26, {pos.x + 40.0f, pos.y + 398.0f}, p.textDim);
        Draw::text(t, ctx.fonts.bold(), Format::fixed(savedKWh * rate, 2), 32, {pos.x + size.x - 40.0f, pos.y + 398.0f}, p.text,
                   Align::Right);

        float by = pos.y + size.y - 120.0f;
        runButton.setRect({pos.x + 40.0f, by}, {size.x * 0.5f - 52.0f, 82.0f});
        resetButton.setRect({pos.x + size.x * 0.5f + 12.0f, by}, {size.x * 0.5f - 52.0f, 82.0f});
        runButton.draw(t, p, ctx.fonts);
        resetButton.draw(t, p, ctx.fonts);
        runtimeButton.setRect({pos.x + size.x - 40.0f - 250.0f, pos.y + 40.0f}, {250.0f, 64.0f});
        runtimeButton.draw(t, p, ctx.fonts);
    }

    void drawRoomCompare(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(4));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Room by room", 38, {pos.x + 40.0f, pos.y + 54.0f}, p.text);
        float lx = pos.x + size.x - 40.0f;
        Draw::text(t, ctx.fonts.regular(), "Optimized", 25, {lx, pos.y + 58.0f}, p.text, Align::Right);
        float w1 = Draw::measure(ctx.fonts.regular(), "Optimized", 25);
        Draw::rounded(t, {lx - w1 - 42.0f, pos.y + 46.0f}, {24.0f, 24.0f}, 7.0f, p.accent);
        float bx = lx - w1 - 42.0f - 36.0f;
        Draw::text(t, ctx.fonts.regular(), ctx.model.isOptimized() ? "Baseline" : "Current", 25, {bx, pos.y + 58.0f}, p.text,
                   Align::Right);
        float w2 = Draw::measure(ctx.fonts.regular(), ctx.model.isOptimized() ? "Baseline" : "Current", 25);
        Draw::rounded(t, {bx - w2 - 42.0f, pos.y + 46.0f}, {24.0f, 24.0f}, 7.0f, p.line);

        const Building& b = ctx.model.current();
        int n = b.getRoomCount();
        if (n == 0) {
            Draw::text(t, ctx.fonts.regular(), "No rooms to compare.", 30, {pos.x + size.x / 2.0f, pos.y + size.y / 2.0f}, p.textDim,
                       Align::Center);
            return;
        }
        int shown = n < MAX_ROOMS ? n : MAX_ROOMS;
        float top = pos.y + 120.0f;
        float rowH = (size.y - 150.0f) / (n < 4 ? 4 : (n > MAX_ROOMS ? MAX_ROOMS : n));
        if (rowH > 96.0f) rowH = 96.0f;
        float labelW = 260.0f;
        float barX = pos.x + 40.0f + labelW;
        float barW = size.x - 80.0f - labelW - 160.0f;
        for (int i = 0; i < shown; ++i) {
            float y = top + i * rowH + rowH / 2.0f;
            Draw::text(t, ctx.fonts.regular(), b.getRoomAt(i).getRoomName(), 28, {pos.x + 40.0f, y}, p.text, Align::Left, labelW - 20.0f);
            float wb = barW * roomBase[i].get();
            float wo = barW * roomOpt[i].get();
            Draw::rounded(t, {barX, y - 24.0f}, {wb < 14.0f ? 14.0f : wb, 20.0f}, 10.0f, p.line);
            Draw::rounded(t, {barX, y + 4.0f}, {wo < 14.0f ? 14.0f : wo, 20.0f}, 10.0f, p.accent);
            Draw::text(t, ctx.fonts.bold(), Format::watts(b.getRoomAt(i).getTotalPowerWatts()), 26, {pos.x + size.x - 40.0f, y}, p.text,
                       Align::Right);
        }
    }

    void drawChanges(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(5));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "What changed", 38, {pos.x + 40.0f, pos.y + 54.0f}, p.text);
        if (!ctx.model.isOptimized()) {
            Draw::text(t, ctx.fonts.regular(), "Lights are capped at 50% brightness and fans", 27,
                       {pos.x + 40.0f, pos.y + 180.0f}, p.textDim, Align::Left, size.x - 80.0f);
            Draw::text(t, ctx.fonts.regular(), "drop to the lowest speed. Air conditioners", 27, {pos.x + 40.0f, pos.y + 224.0f},
                       p.textDim, Align::Left, size.x - 80.0f);
            Draw::text(t, ctx.fonts.regular(), "and heaters stay under your control.", 27, {pos.x + 40.0f, pos.y + 268.0f},
                       p.textDim, Align::Left, size.x - 80.0f);
            return;
        }
        Draw::text(t, ctx.fonts.regular(), std::to_string(changeTotal) + " device settings adjusted", 25, {pos.x + 40.0f, pos.y + 98.0f},
                   p.textDim);
        if (changeTotal == 0) {
            Draw::text(t, ctx.fonts.bold(), "Already efficient", 32, {pos.x + size.x / 2.0f, pos.y + size.y / 2.0f}, p.good, Align::Center);
            return;
        }
        float rowH = (size.y - 160.0f) / MAX_CHANGES;
        for (int i = 0; i < changeCount; ++i) {
            float y = pos.y + 150.0f + i * rowH;
            Draw::line(t, {pos.x + 40.0f, y}, {pos.x + size.x - 40.0f, y}, 1.5f, p.line);
            Draw::text(t, ctx.fonts.bold(), changes[i].title, 26, {pos.x + 40.0f, y + rowH * 0.3f}, p.text, Align::Left,
                       size.x - 240.0f);
            Draw::text(t, ctx.fonts.regular(), changes[i].detail, 23, {pos.x + 40.0f, y + rowH * 0.7f}, p.textDim, Align::Left,
                       size.x - 240.0f);
            Draw::text(t, ctx.fonts.bold(), changes[i].delta, 26, {pos.x + size.x - 40.0f, y + rowH * 0.5f}, p.good, Align::Right);
        }
        if (changeTotal > changeCount) {
            Draw::text(t, ctx.fonts.regular(), "+" + std::to_string(changeTotal - changeCount) + " more", 23,
                       {pos.x + size.x - 40.0f, pos.y + 98.0f}, p.textDim, Align::Right);
        }
    }

public:
    OptimizeScreen(Context& context, std::function<void()> runtimeFn)
        : Screen(context), gaugeBase(0.0f, 4.0f), gaugeOpt(0.0f, 4.0f), savedWatts(0.0f, 4.0f), savedPercent(0.0f, 4.0f),
          changeCount(0), changeTotal(0), runButton("Run optimization", ButtonStyle::Primary, 28),
          resetButton("Reset to baseline", ButtonStyle::Ghost, 28), runtimeButton("Set runtime", ButtonStyle::Ghost, 26),
          onRuntime(runtimeFn) {
        for (int i = 0; i < MAX_ROOMS; ++i) {
            roomBase[i] = AnimatedValue(0.0f, 4.5f);
            roomOpt[i] = AnimatedValue(0.0f, 4.5f);
        }
    }

    void onEnter() override {
        Screen::onEnter();
        gaugeBase.snap(0.0f);
        gaugeOpt.snap(0.0f);
        savedWatts.snap(0.0f);
        savedPercent.snap(0.0f);
        for (int i = 0; i < MAX_ROOMS; ++i) {
            roomBase[i].snap(0.0f);
            roomOpt[i].snap(0.0f);
        }
    }

    void update(float dt, const Pointer& ptr) override {
        runButton.update(dt, ptr);
        resetButton.update(dt, ptr);
        runtimeButton.update(dt, ptr);
        if (!ctx.model.hasBuilding()) return;

        bool opt = ctx.model.isOptimized();
        runButton.setEnabled(!opt);
        resetButton.setEnabled(opt);
        const Building& now = ctx.model.current();
        double nowW = now.getTotalPowerWatts();
        double baseW = opt ? ctx.model.baseline().getTotalPowerWatts() : nowW;
        gaugeBase.set(static_cast<float>(baseW));
        gaugeOpt.set(opt ? static_cast<float>(nowW) : 0.0f);
        savedWatts.set(opt ? static_cast<float>(baseW - nowW) : 0.0f);
        savedPercent.set(opt && baseW > 0.0 ? static_cast<float>((baseW - nowW) / baseW * 100.0) : 0.0f);
        gaugeBase.update(dt);
        gaugeOpt.update(dt);
        savedWatts.update(dt);
        savedPercent.update(dt);

        double maxP = 1.0;
        for (int i = 0; i < now.getRoomCount(); ++i) {
            double b = opt && i < ctx.model.baseline().getRoomCount() ? ctx.model.baseline().getRoomAt(i).getTotalPowerWatts()
                                                                      : now.getRoomAt(i).getTotalPowerWatts();
            if (b > maxP) maxP = b;
        }
        for (int i = 0; i < MAX_ROOMS; ++i) {
            if (i < now.getRoomCount()) {
                double cur = now.getRoomAt(i).getTotalPowerWatts();
                double base = opt && i < ctx.model.baseline().getRoomCount() ? ctx.model.baseline().getRoomAt(i).getTotalPowerWatts() : cur;
                roomBase[i].set(static_cast<float>(base / maxP));
                roomOpt[i].set(static_cast<float>(cur / maxP));
            } else {
                roomBase[i].set(0.0f);
                roomOpt[i].set(0.0f);
            }
            roomBase[i].update(dt);
            roomOpt[i].update(dt);
        }
        collectChanges();
    }

    void handle(const Input& in) override {
        if (!ctx.model.hasBuilding()) return;
        if (runButton.handle(in)) {
            try {
                ctx.model.optimize();
                ctx.toasts.success("Optimization applied.");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        if (resetButton.handle(in)) {
            try {
                ctx.model.resetToBaseline();
                ctx.toasts.info("Reset to baseline.");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        if (runtimeButton.handle(in) && onRuntime) onRuntime();
    }

    void draw(sf::RenderTarget& t) override {
        drawHeader(t, "Optimization", "Compare baseline consumption with the optimized settings");
        if (!ctx.model.hasBuilding()) {
            drawEmpty(t, "No building yet", "Create or load a building from the Data tab first.");
            return;
        }
        const Palette& p = ctx.pal();
        bool opt = ctx.model.isOptimized();
        float gap = 28.0f;
        float gw = 640.0f;
        float gh = 560.0f;
        double hours = ctx.model.runtime();
        double rate = ctx.model.current().getElectricityRatePerKWh();
        float scale = gaugeBase.get() > 1.0f ? gaugeBase.get() * 1.2f : 100.0f;
        if (gaugeBase.goal() > 1.0f) scale = gaugeBase.goal() * 1.2f;
        std::string baseCaption = Format::fixed(gaugeBase.get() / 1000.0 * hours, 3) + " kWh  ·  cost " +
                                  Format::fixed(gaugeBase.get() / 1000.0 * hours * rate, 2);
        std::string optCaption = opt ? Format::fixed(gaugeOpt.get() / 1000.0 * hours, 3) + " kWh  ·  cost " +
                                       Format::fixed(gaugeOpt.get() / 1000.0 * hours * rate, 2)
                                     : "Waiting for optimization";
        drawGauge(t, {Layout::LEFT, Layout::TOP}, {gw, gh}, opt ? "Baseline" : "Current", gaugeBase.get(), scale, true, baseCaption,
                  opt ? Palette::mixColor(p.accentSoft, p.textDim, 0.55f) : p.accentSoft, 1);
        drawGauge(t, {Layout::LEFT + gw + gap, Layout::TOP}, {gw, gh}, "Optimized", gaugeOpt.get(), scale, opt, optCaption,
                  p.accent, 2);
        float sx = Layout::LEFT + (gw + gap) * 2;
        drawSavings(t, {sx, Layout::TOP}, {Layout::RIGHT - sx, gh});

        float row2 = Layout::TOP + gh + gap;
        float h2 = Layout::BOTTOM - row2;
        float lw = gw * 2 + gap;
        drawRoomCompare(t, {Layout::LEFT, row2}, {lw, h2});
        drawChanges(t, {Layout::LEFT + lw + gap, row2}, {Layout::RIGHT - Layout::LEFT - lw - gap, h2});
    }
};

#endif
