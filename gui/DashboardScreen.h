#ifndef GUI_DASHBOARDSCREEN_H
#define GUI_DASHBOARDSCREEN_H

#include "Screen.h"
#include "Button.h"

class DashboardScreen : public Screen {
private:
    static const int STAT_CARDS = 5;
    static const int MAX_BARS = 7;
    static const int MAX_HOURS = 24;

    AnimatedValue statValue[STAT_CARDS];
    AnimatedValue roomBar[MAX_BARS];
    AnimatedValue typeShare[DeviceKit::TYPE_COUNT];
    AnimatedValue hourBase[MAX_HOURS];
    AnimatedValue hourOpt[MAX_HOURS];
    Button createButton;
    Button loadButton;
    std::function<void()> onCreate;
    std::function<void()> onLoad;

    void drawStat(sf::RenderTarget& t, int i, sf::Vector2f pos, sf::Vector2f size, const std::string& label,
                  const std::string& value, const std::string& sub, int icon) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(1 + i));
        drawCard(t, pos, size, 28.0f);
        sf::Vector2f ic(pos.x + 58.0f, pos.y + 62.0f);
        Draw::circle(t, ic, 36.0f, p.panelAlt);
        if (icon == 0) Icons::bolt(t, ic, 38.0f, p.accent);
        else if (icon == 1) Icons::battery(t, ic, 40.0f, p.accent);
        else if (icon == 2) Icons::coin(t, ic, 40.0f, p.accent);
        else if (icon == 3) Icons::thermometer(t, ic, 40.0f, p.accent);
        else Icons::check(t, ic, 40.0f, 7.0f, p.accent);
        Draw::text(t, ctx.fonts.regular(), label, 27, {pos.x + 114.0f, pos.y + 62.0f}, p.textDim, Align::Left,
                   size.x - 140.0f);
        Draw::textFit(t, ctx.fonts.bold(), value, 56, {pos.x + 30.0f, pos.y + 135.0f}, p.text, Align::Left, size.x - 50.0f);
        Draw::text(t, ctx.fonts.regular(), sub, 25, {pos.x + 30.0f, pos.y + 188.0f}, p.textDim, Align::Left, size.x - 50.0f);
    }

    void drawRoomBars(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(6));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Power by room", 38, {pos.x + 40.0f, pos.y + 52.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), "Live draw of every room", 26, {pos.x + 40.0f, pos.y + 94.0f}, p.textDim);

        const Building& b = ctx.model.current();
        int n = b.getRoomCount();
        if (n == 0) {
            Draw::text(t, ctx.fonts.regular(), "No rooms yet. Add one in the Rooms tab.", 30,
                       {pos.x + size.x / 2.0f, pos.y + size.y / 2.0f + 30.0f}, p.textDim, Align::Center);
            return;
        }
        int shown = n < MAX_BARS ? n : MAX_BARS;
        float top = pos.y + 150.0f;
        float rowH = (size.y - 190.0f) / (n < 4 ? 4 : (n > MAX_BARS ? MAX_BARS : n));
        if (rowH > 96.0f) rowH = 96.0f;
        float labelW = 270.0f;
        float barX = pos.x + 40.0f + labelW;
        float barW = size.x - 80.0f - labelW - 190.0f;
        for (int i = 0; i < shown; ++i) {
            const Room& r = b.getRoomAt(i);
            float y = top + i * rowH + rowH / 2.0f;
            Draw::text(t, ctx.fonts.regular(), r.getRoomName(), 29, {pos.x + 40.0f, y}, p.text, Align::Left, labelW - 20.0f);
            Draw::rounded(t, {barX, y - 15.0f}, {barW, 30.0f}, 15.0f, p.panelAlt);
            float w = barW * roomBar[i].get();
            if (w > 2.0f) {
                Draw::rounded(t, {barX, y - 15.0f}, {w < 30.0f ? 30.0f : w, 30.0f}, 15.0f, p.accent);
                Draw::gradientH(t, {barX + 12.0f, y - 11.0f}, {w > 40.0f ? w - 24.0f : 6.0f, 10.0f},
                                sf::Color(255, 255, 255, 0), sf::Color(255, 255, 255, 70));
            }
            Draw::text(t, ctx.fonts.bold(), Format::watts(r.getTotalPowerWatts()), 28, {pos.x + size.x - 40.0f, y}, p.text,
                       Align::Right);
        }
        if (n > shown) {
            Draw::text(t, ctx.fonts.regular(), "+" + std::to_string(n - shown) + " more rooms", 25,
                       {pos.x + 40.0f, pos.y + size.y - 28.0f}, p.textDim);
        }
    }

    void drawDonut(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(7));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Load by device type", 38, {pos.x + 40.0f, pos.y + 52.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), "Share of total power", 26, {pos.x + 40.0f, pos.y + 94.0f}, p.textDim);

        sf::Vector2f c(pos.x + 250.0f, pos.y + size.y / 2.0f + 52.0f);
        float rOut = 170.0f;
        float rIn = 112.0f;
        Draw::ring(t, c, rIn, rOut, 0.0f, 360.0f, p.panelAlt);

        sf::Color tones[DeviceKit::TYPE_COUNT];
        tones[0] = Palette::mixColor(p.accentSoft, sf::Color(255, 255, 255), 0.6f);
        tones[1] = p.accentSoft;
        tones[2] = p.accent;
        tones[3] = Palette::mixColor(p.accent, sf::Color(0, 20, 90), 0.55f);

        float total = 0.0f;
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) total += typeShare[i].get();
        float start = -90.0f;
        if (total > 0.5f) {
            for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) {
                float sweep = 360.0f * typeShare[i].get() / total;
                if (sweep > 0.4f) Draw::ring(t, c, rIn, rOut, start, sweep - 1.2f, tones[i]);
                start += sweep;
            }
        }
        Draw::textFit(t, ctx.fonts.bold(), Format::grouped(statValue[0].get(), 0), 40, {c.x, c.y - 12.0f}, p.text,
                      Align::Center, rIn * 1.7f);
        Draw::text(t, ctx.fonts.regular(), "watts", 24, {c.x, c.y + 28.0f}, p.textDim, Align::Center);

        float lx = pos.x + 490.0f;
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) {
            float y = pos.y + 200.0f + i * 84.0f;
            Draw::rounded(t, {lx, y - 13.0f}, {26.0f, 26.0f}, 8.0f, tones[i]);
            Draw::text(t, ctx.fonts.regular(), DeviceKit::typeName(i), 27, {lx + 46.0f, y - 12.0f}, p.text, Align::Left,
                       size.x - 490.0f - 50.0f);
            double w = ctx.model.powerByType(ctx.model.current(), i);
            Draw::text(t, ctx.fonts.bold(), Format::watts(w), 25, {lx + 46.0f, y + 24.0f}, p.textDim);
        }
    }

    void drawHourly(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(8));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Energy per hour", 38, {pos.x + 40.0f, pos.y + 52.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), "kWh over the simulated runtime", 26, {pos.x + 40.0f, pos.y + 94.0f}, p.textDim);

        float lx = pos.x + size.x - 40.0f;
        if (ctx.model.isOptimized()) {
            Draw::text(t, ctx.fonts.regular(), "Optimized", 26, {lx, pos.y + 56.0f}, p.text, Align::Right);
            float w = Draw::measure(ctx.fonts.regular(), "Optimized", 26);
            Draw::rounded(t, {lx - w - 44.0f, pos.y + 43.0f}, {26.0f, 26.0f}, 8.0f, p.accent);
            float bx = lx - w - 44.0f - 40.0f;
            Draw::text(t, ctx.fonts.regular(), "Baseline", 26, {bx, pos.y + 56.0f}, p.text, Align::Right);
            float bw = Draw::measure(ctx.fonts.regular(), "Baseline", 26);
            Draw::rounded(t, {bx - bw - 44.0f, pos.y + 43.0f}, {26.0f, 26.0f}, 8.0f, p.line);
        }

        int hours = static_cast<int>(std::ceil(ctx.model.runtime()));
        if (hours < 1) hours = 1;
        if (hours > MAX_HOURS) hours = MAX_HOURS;
        double nowKW = ctx.model.current().getTotalPowerKW();
        double baseKW = ctx.model.isOptimized() ? ctx.model.baseline().getTotalPowerKW() : nowKW;
        double peak = baseKW > nowKW ? baseKW : nowKW;
        if (peak < 0.001) peak = 0.001;

        float cx = pos.x + 130.0f;
        float cy = pos.y + 150.0f;
        float cw = size.x - 130.0f - 50.0f;
        float ch = size.y - 150.0f - 80.0f;
        for (int g = 0; g <= 4; ++g) {
            float y = cy + ch - ch * g / 4.0f;
            Draw::line(t, {cx, y}, {cx + cw, y}, 1.5f, p.line);
            Draw::text(t, ctx.fonts.regular(), Format::fixed(peak * 1.15 * g / 4.0, 2), 22, {cx - 18.0f, y}, p.textDim,
                       Align::Right);
        }
        float slot = cw / hours;
        float bw = slot * 0.62f;
        if (bw > 150.0f) bw = 150.0f;
        bool two = ctx.model.isOptimized();
        float single = two ? bw / 2.0f - 4.0f : bw;
        for (int h = 0; h < hours; ++h) {
            float x = cx + slot * h + (slot - bw) / 2.0f;
            float hb = ch * hourBase[h].get();
            float ho = ch * hourOpt[h].get();
            if (two) {
                Draw::rounded(t, {x, cy + ch - hb}, {single, hb < 6.0f ? 6.0f : hb}, 7.0f, p.line);
                Draw::rounded(t, {x + single + 8.0f, cy + ch - ho}, {single, ho < 6.0f ? 6.0f : ho}, 7.0f, p.accent);
            } else {
                float v = ho < 6.0f ? 6.0f : ho;
                Draw::rounded(t, {x, cy + ch - v}, {single, v}, 9.0f, p.accent);
                Draw::gradientV(t, {x + 4.0f, cy + ch - v + 4.0f}, {single - 8.0f, v > 20.0f ? v - 8.0f : 4.0f},
                                sf::Color(255, 255, 255, 60), sf::Color(255, 255, 255, 0));
            }
            if (hours <= 12 || h % 2 == 0) {
                Draw::text(t, ctx.fonts.regular(), "h" + std::to_string(h + 1), 22, {x + bw / 2.0f, cy + ch + 34.0f}, p.textDim,
                           Align::Center);
            }
        }
    }

public:
    DashboardScreen(Context& context, std::function<void()> create, std::function<void()> load)
        : Screen(context), createButton("Create building", ButtonStyle::Primary, 32),
          loadButton("Load from files", ButtonStyle::Ghost, 32), onCreate(create), onLoad(load) {
        for (int i = 0; i < STAT_CARDS; ++i) statValue[i] = AnimatedValue(0.0f, 5.0f);
        for (int i = 0; i < MAX_BARS; ++i) roomBar[i] = AnimatedValue(0.0f, 4.5f);
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) typeShare[i] = AnimatedValue(0.0f, 4.5f);
        for (int i = 0; i < MAX_HOURS; ++i) {
            hourBase[i] = AnimatedValue(0.0f, 4.0f);
            hourOpt[i] = AnimatedValue(0.0f, 4.0f);
        }
    }

    void onEnter() override {
        Screen::onEnter();
        for (int i = 0; i < STAT_CARDS; ++i) statValue[i].snap(0.0f);
        for (int i = 0; i < MAX_BARS; ++i) roomBar[i].snap(0.0f);
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) typeShare[i].snap(0.0f);
        for (int i = 0; i < MAX_HOURS; ++i) {
            hourBase[i].snap(0.0f);
            hourOpt[i].snap(0.0f);
        }
    }

    void update(float dt, const Pointer& ptr) override {
        createButton.setRect({Layout::LEFT + Layout::WIDTH / 2.0f - 340.0f, Layout::TOP + Layout::HEIGHT / 2.0f + 220.0f},
                             {320.0f, 86.0f});
        loadButton.setRect({Layout::LEFT + Layout::WIDTH / 2.0f + 20.0f, Layout::TOP + Layout::HEIGHT / 2.0f + 220.0f},
                           {320.0f, 86.0f});
        createButton.update(dt, ptr);
        loadButton.update(dt, ptr);
        if (!ctx.model.hasBuilding()) return;

        BuildingStats s = ctx.model.stats();
        statValue[0].set(static_cast<float>(s.powerW));
        statValue[1].set(static_cast<float>(s.energyKWh));
        statValue[2].set(static_cast<float>(s.cost));
        statValue[3].set(static_cast<float>(s.avgTemp));
        statValue[4].set(static_cast<float>(s.comfortable));
        for (int i = 0; i < STAT_CARDS; ++i) statValue[i].update(dt);

        const Building& b = ctx.model.current();
        double maxP = 1.0;
        for (int i = 0; i < b.getRoomCount(); ++i) {
            if (b.getRoomAt(i).getTotalPowerWatts() > maxP) maxP = b.getRoomAt(i).getTotalPowerWatts();
        }
        for (int i = 0; i < MAX_BARS; ++i) {
            roomBar[i].set(i < b.getRoomCount() ? static_cast<float>(b.getRoomAt(i).getTotalPowerWatts() / maxP) : 0.0f);
            roomBar[i].update(dt);
        }
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) {
            typeShare[i].set(static_cast<float>(ctx.model.powerByType(b, i)));
            typeShare[i].update(dt);
        }

        double nowKW = b.getTotalPowerKW();
        double baseKW = ctx.model.isOptimized() ? ctx.model.baseline().getTotalPowerKW() : nowKW;
        double peak = (baseKW > nowKW ? baseKW : nowKW) * 1.15;
        if (peak < 0.001) peak = 0.001;
        int hours = static_cast<int>(std::ceil(ctx.model.runtime()));
        for (int h = 0; h < MAX_HOURS; ++h) {
            float frac = static_cast<float>(ctx.model.runtime() - h);
            if (frac > 1.0f) frac = 1.0f;
            bool live = h < hours && frac > 0.0f;
            hourBase[h].set(live ? static_cast<float>(baseKW * frac / peak) : 0.0f);
            hourOpt[h].set(live ? static_cast<float>(nowKW * frac / peak) : 0.0f);
            hourBase[h].update(dt);
            hourOpt[h].update(dt);
        }
    }

    void handle(const Input& in) override {
        if (!ctx.model.hasBuilding()) {
            if (createButton.handle(in) && onCreate) onCreate();
            if (loadButton.handle(in) && onLoad) onLoad();
        }
    }

    void draw(sf::RenderTarget& t) override {
        const Palette& p = ctx.pal();
        drawHeader(t, "Energy Dashboard", "Live overview of consumption, cost and comfort");
        if (!ctx.model.hasBuilding()) {
            drawEmpty(t, "No building yet", "Create a new building or load one from your files to see live data.");
            createButton.draw(t, p, ctx.fonts);
            loadButton.draw(t, p, ctx.fonts);
            return;
        }

        BuildingStats s = ctx.model.stats();
        float gap = 28.0f;
        float cw = (Layout::WIDTH - gap * (STAT_CARDS - 1)) / STAT_CARDS;
        float ch = 236.0f;
        double rate = ctx.model.current().getElectricityRatePerKWh();
        drawStat(t, 0, {Layout::LEFT, Layout::TOP}, {cw, ch}, "Total power", Format::watts(statValue[0].get()),
                 std::to_string(s.devicesOn) + " of " + std::to_string(s.devices) + " devices on", 0);
        drawStat(t, 1, {Layout::LEFT + (cw + gap), Layout::TOP}, {cw, ch}, "Energy",
                 Format::fixed(statValue[1].get(), 3) + " kWh", "over " + Format::fixed(ctx.model.runtime(), 1) + " h", 1);
        drawStat(t, 2, {Layout::LEFT + (cw + gap) * 2, Layout::TOP}, {cw, ch}, "Cost", Format::fixed(statValue[2].get(), 2),
                 "at " + Format::fixed(rate, 2) + " per kWh", 2);
        drawStat(t, 3, {Layout::LEFT + (cw + gap) * 3, Layout::TOP}, {cw, ch}, "Avg temperature",
                 Format::celsius(statValue[3].get()), std::to_string(s.rooms) + " rooms monitored", 3);
        drawStat(t, 4, {Layout::LEFT + (cw + gap) * 4, Layout::TOP}, {cw, ch}, "Comfort",
                 std::to_string(static_cast<int>(statValue[4].get() + 0.5f)) + " / " + std::to_string(s.rooms),
                 "rooms in comfort range", 4);

        float row2 = Layout::TOP + ch + gap;
        float row2h = 500.0f;
        float leftW = Layout::WIDTH * 0.6f - gap / 2.0f;
        drawRoomBars(t, {Layout::LEFT, row2}, {leftW, row2h});
        drawDonut(t, {Layout::LEFT + leftW + gap, row2}, {Layout::WIDTH - leftW - gap, row2h});

        float row3 = row2 + row2h + gap;
        drawHourly(t, {Layout::LEFT, row3}, {Layout::WIDTH, Layout::BOTTOM - row3});
    }
};

#endif
