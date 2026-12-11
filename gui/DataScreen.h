#ifndef GUI_DATASCREEN_H
#define GUI_DATASCREEN_H

#include "Screen.h"
#include "Button.h"
#include "TextField.h"

class DataScreen : public Screen {
private:
    TextField buildingField;
    TextField devicesField;
    Button loadButton;
    Button saveButton;
    Button exportButton;
    Button newButton;
    std::function<void()> onNew;
    bool fieldsPrimed;

    void primeFields() {
        buildingField.configure(ctx.model.buildingPath(), "building file", false, 120);
        devicesField.configure(ctx.model.devicesPath(), "devices file", false, 120);
        fieldsPrimed = true;
    }

    void drawFiles(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(1));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Files", 40, {pos.x + 40.0f, pos.y + 56.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), "Load or save the building and its devices", 26, {pos.x + 40.0f, pos.y + 102.0f}, p.textDim);

        Draw::text(t, ctx.fonts.regular(), "Building file", 25, {pos.x + 40.0f, pos.y + 176.0f}, p.textDim);
        buildingField.setRect({pos.x + 40.0f, pos.y + 202.0f}, {size.x - 80.0f, 72.0f});
        buildingField.draw(t, p, ctx.fonts);
        Draw::text(t, ctx.fonts.regular(), "Devices file", 25, {pos.x + 40.0f, pos.y + 318.0f}, p.textDim);
        devicesField.setRect({pos.x + 40.0f, pos.y + 344.0f}, {size.x - 80.0f, 72.0f});
        devicesField.draw(t, p, ctx.fonts);

        float by = pos.y + size.y - 124.0f;
        float bw = (size.x - 80.0f - 48.0f) / 3.0f;
        loadButton.setRect({pos.x + 40.0f, by}, {bw, 84.0f});
        saveButton.setRect({pos.x + 40.0f + bw + 24.0f, by}, {bw, 84.0f});
        exportButton.setRect({pos.x + 40.0f + (bw + 24.0f) * 2, by}, {bw, 84.0f});
        loadButton.draw(t, p, ctx.fonts);
        saveButton.draw(t, p, ctx.fonts);
        exportButton.draw(t, p, ctx.fonts);
    }

    void drawInfo(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(2));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Building", 40, {pos.x + 40.0f, pos.y + 56.0f}, p.text);
        newButton.setRect({pos.x + size.x - 40.0f - 270.0f, pos.y + 24.0f}, {270.0f, 66.0f});
        newButton.draw(t, p, ctx.fonts);

        if (!ctx.model.hasBuilding()) {
            Draw::text(t, ctx.fonts.regular(), "Nothing loaded yet.", 30, {pos.x + size.x / 2.0f, pos.y + size.y / 2.0f}, p.textDim,
                       Align::Center);
            return;
        }
        const Building& b = ctx.model.current();
        BuildingStats s = ctx.model.stats();
        Draw::text(t, ctx.fonts.bold(), b.getBuildingName(), 50, {pos.x + 40.0f, pos.y + 150.0f}, p.accentSoft, Align::Left, size.x - 80.0f);
        const char* labels[5] = {"Building ID", "Rate per kWh", "Rooms", "Devices", "Runtime"};
        std::string values[5] = {std::to_string(b.getBuildingId()), Format::fixed(b.getElectricityRatePerKWh(), 2),
                                 std::to_string(s.rooms), std::to_string(s.devices) + " (" + std::to_string(s.devicesOn) + " on)",
                                 Format::fixed(ctx.model.runtime(), 1) + " h"};
        for (int i = 0; i < 5; ++i) {
            float y = pos.y + 226.0f + i * 52.0f;
            Draw::text(t, ctx.fonts.regular(), labels[i], 27, {pos.x + 40.0f, y}, p.textDim);
            Draw::text(t, ctx.fonts.bold(), values[i], 29, {pos.x + size.x - 40.0f, y}, p.text, Align::Right);
        }
        std::string state = ctx.model.isDirty() ? "Unsaved changes" : "Saved";
        sf::Color tone = ctx.model.isDirty() ? p.warn : p.good;
        float w = Draw::measure(ctx.fonts.bold(), state, 24) + 56.0f;
        Draw::rounded(t, {pos.x + 40.0f, pos.y + size.y - 84.0f}, {w, 48.0f}, 24.0f, sf::Color(tone.r, tone.g, tone.b, 40), tone, 2.0f);
        Draw::circle(t, {pos.x + 64.0f, pos.y + size.y - 60.0f}, 7.0f, tone);
        Draw::text(t, ctx.fonts.bold(), state, 24, {pos.x + 84.0f, pos.y + size.y - 60.0f}, tone);
    }

    void drawActivity(sf::RenderTarget& t, sf::Vector2f pos, sf::Vector2f size) {
        const Palette& p = ctx.pal();
        RevealScope scope(t, stagger(3));
        drawCard(t, pos, size);
        Draw::text(t, ctx.fonts.bold(), "Activity", 40, {pos.x + 40.0f, pos.y + 56.0f}, p.text);
        int n = ctx.model.noteCount();
        if (n == 0) {
            Draw::text(t, ctx.fonts.regular(), "Actions will appear here.", 28, {pos.x + 40.0f, pos.y + 140.0f}, p.textDim);
            return;
        }
        float rowH = (size.y - 130.0f) / 9.0f;
        for (int i = 0; i < n; ++i) {
            float y = pos.y + 120.0f + i * rowH + rowH / 2.0f;
            float a = Easing::outCubic((enterAge - 0.3f - i * 0.05f) / 0.4f);
            float saved = Draw::alphaScale();
            Draw::alphaScale() = saved * a * (1.0f - i * 0.07f);
            Draw::circle(t, {pos.x + 52.0f, y}, 7.0f, i == 0 ? p.accent : p.line);
            Draw::text(t, ctx.fonts.regular(), ctx.model.noteAt(i), 27, {pos.x + 84.0f, y}, i == 0 ? p.text : p.textDim, Align::Left,
                       size.x - 130.0f);
            Draw::alphaScale() = saved;
        }
    }

public:
    DataScreen(Context& context, std::function<void()> newBuilding)
        : Screen(context), loadButton("Load", ButtonStyle::Primary, 30), saveButton("Save", ButtonStyle::Ghost, 30),
          exportButton("Export results", ButtonStyle::Ghost, 30), newButton("New building", ButtonStyle::Ghost, 26),
          onNew(newBuilding), fieldsPrimed(false) {
    }

    void onEnter() override {
        Screen::onEnter();
        primeFields();
    }

    void update(float dt, const Pointer& ptr) override {
        if (!fieldsPrimed) primeFields();
        buildingField.update(dt);
        devicesField.update(dt);
        loadButton.update(dt, ptr);
        saveButton.update(dt, ptr);
        exportButton.update(dt, ptr);
        newButton.update(dt, ptr);
        saveButton.setEnabled(ctx.model.hasBuilding());
        exportButton.setEnabled(ctx.model.hasBuilding());
    }

    void handle(const Input& in) override {
        buildingField.handleClick(in);
        devicesField.handleClick(in);
        buildingField.handleKeys(in);
        devicesField.handleKeys(in);

        if (loadButton.handle(in)) {
            try {
                ctx.model.loadFromFiles(Parse::trim(buildingField.getText()), Parse::trim(devicesField.getText()));
                ctx.toasts.success("Building loaded.");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        if (saveButton.handle(in)) {
            try {
                ctx.model.saveToFiles(Parse::trim(buildingField.getText()), Parse::trim(devicesField.getText()));
                ctx.toasts.success("Saved to files.");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        if (exportButton.handle(in)) {
            try {
                ctx.model.exportResults();
                ctx.toasts.success("Results exported to " + ctx.model.resultsPath() + ".");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        if (newButton.handle(in) && onNew) onNew();
    }

    void draw(sf::RenderTarget& t) override {
        drawHeader(t, "Data & Files", "Load, save and export your building");
        float gap = 28.0f;
        float h1 = 600.0f;
        float lw = Layout::WIDTH * 0.6f - gap / 2.0f;
        drawFiles(t, {Layout::LEFT, Layout::TOP}, {lw, h1});
        drawInfo(t, {Layout::LEFT + lw + gap, Layout::TOP}, {Layout::WIDTH - lw - gap, h1});
        drawActivity(t, {Layout::LEFT, Layout::TOP + h1 + gap}, {Layout::WIDTH, Layout::BOTTOM - Layout::TOP - h1 - gap});
    }
};

#endif
