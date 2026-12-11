#ifndef GUI_ROOMSSCREEN_H
#define GUI_ROOMSSCREEN_H

#include "Screen.h"
#include "Button.h"
#include "Toggle.h"
#include "Slider.h"

class RoomsScreen : public Screen {
private:
    static const int PAGE_SLOTS = 6;
    static const int ROW_SLOTS = 5;
    static constexpr float CARD_W = 476.0f;
    static constexpr float CARD_H = 296.0f;
    static constexpr float GAP = 28.0f;
    static constexpr float ROW_H = 150.0f;

    int selectedRoom;
    int page;
    int firstDevice;
    AnimatedValue slotHover[PAGE_SLOTS];
    AnimatedValue powerBar[PAGE_SLOTS];

    Toggle rowToggle[ROW_SLOTS];
    Slider rowSlider[ROW_SLOTS];
    Button rowDelete[ROW_SLOTS];
    Button tempMinus;
    Button tempPlus;
    Button editClimate;
    Button addDeviceButton;
    Button prevPage;
    Button nextPage;
    std::function<void()> onAddRoom;
    std::function<void()> onAddDevice;
    std::function<void()> onEditClimate;

    sf::Vector2f panelPos() const { return {Layout::LEFT + CARD_W * 2 + GAP * 2, Layout::TOP}; }
    sf::Vector2f panelSize() const { return {Layout::RIGHT - panelPos().x, Layout::HEIGHT}; }

    sf::Vector2f slotPos(int slot) const {
        int col = slot % 2;
        int row = slot / 2;
        return {Layout::LEFT + col * (CARD_W + GAP), Layout::TOP + row * (CARD_H + GAP)};
    }

    int totalEntries() const { return ctx.model.current().getRoomCount() + 1; }
    int pageCount() const { return (totalEntries() + PAGE_SLOTS - 1) / PAGE_SLOTS; }

    void clampState() {
        int rooms = ctx.model.current().getRoomCount();
        if (selectedRoom >= rooms) selectedRoom = rooms - 1;
        if (selectedRoom < 0) selectedRoom = rooms > 0 ? 0 : -1;
        if (page >= pageCount()) page = pageCount() - 1;
        if (page < 0) page = 0;
        if (selectedRoom >= 0) {
            int devs = ctx.model.current().getRoomAt(selectedRoom).getDeviceCount();
            int maxFirst = devs - ROW_SLOTS;
            if (maxFirst < 0) maxFirst = 0;
            if (firstDevice > maxFirst) firstDevice = maxFirst;
            if (firstDevice < 0) firstDevice = 0;
        }
    }

    void afterEdit(bool wasOptimized) {
        if (wasOptimized && !ctx.model.isOptimized()) {
            ctx.toasts.info("Comparison cleared because the building changed.");
        }
    }

    std::string comfortLabel(const Room& r) const {
        if (r.isComfortable()) return "Comfortable";
        return r.getCurrentTemp() < r.getComfortMin() ? "Too cold" : "Too warm";
    }

    void syncRow(int i, int deviceIndex, const Room& room) {
        const ElectricalDevice* dev = room.getDeviceAt(deviceIndex);
        int type = DeviceKit::typeIndex(dev->getDeviceType());
        if (rowToggle[i].getValue() != dev->getIsOn()) rowToggle[i].setValue(dev->getIsOn());
        rowSlider[i].setRange(DeviceKit::settingMin(type), DeviceKit::settingMax(type), DeviceKit::settingStep(type));
        if (!rowSlider[i].isDragging()) rowSlider[i].setValue(DeviceKit::getSetting(dev));
    }

    void drawRoomCard(sf::RenderTarget& t, int slot, int entry) {
        const Palette& p = ctx.pal();
        const Building& b = ctx.model.current();
        sf::Vector2f pos = slotPos(slot);
        float lift = slotHover[slot].get() * 8.0f;
        RevealScope scope(t, stagger(1 + slot));
        sf::Vector2f cp(pos.x, pos.y - lift);
        sf::Vector2f size(CARD_W, CARD_H);

        if (entry == b.getRoomCount()) {
            Draw::shadow(t, cp, size, 30.0f, p.shadow, 0.6f);
            Draw::rounded(t, cp, size, 30.0f, p.panel, Palette::mixColor(p.line, p.accent, slotHover[slot].get()), 3.0f);
            sf::Vector2f c(cp.x + size.x / 2.0f, cp.y + size.y / 2.0f - 20.0f);
            Draw::circle(t, c, 56.0f + slotHover[slot].get() * 6.0f, Palette::mixColor(p.panelAlt, p.accent, slotHover[slot].get() * 0.5f));
            Icons::plus(t, c, 52.0f, 8.0f, Palette::mixColor(p.accent, p.onAccent, slotHover[slot].get()));
            Draw::text(t, ctx.fonts.bold(), "Add room", 32, {c.x, c.y + 100.0f}, p.text, Align::Center);
            return;
        }

        const Room& r = b.getRoomAt(entry);
        bool sel = entry == selectedRoom;
        Draw::shadow(t, cp, size, 30.0f, p.shadow, sel ? 1.4f : 0.9f);
        Draw::rounded(t, cp, size, 30.0f, sel ? Palette::mixColor(p.panel, p.accent, 0.1f) : p.panel,
                      sel ? p.accent : p.line, sel ? 4.0f : 1.5f);

        Draw::text(t, ctx.fonts.bold(), r.getRoomName(), 36, {cp.x + 30.0f, cp.y + 52.0f}, p.text, Align::Left, size.x - 60.0f);
        Draw::text(t, ctx.fonts.regular(), "ID " + std::to_string(r.getRoomId()) + "  ·  " +
                   std::to_string(r.getDeviceCount()) + " devices", 24, {cp.x + 30.0f, cp.y + 96.0f}, p.textDim);

        bool ok = r.isComfortable();
        sf::Color tone = ok ? p.good : p.bad;
        std::string label = comfortLabel(r);
        float lw = Draw::measure(ctx.fonts.bold(), label, 23) + 54.0f;
        Draw::rounded(t, {cp.x + size.x - lw - 24.0f, cp.y + 114.0f}, {lw, 44.0f}, 22.0f,
                      sf::Color(tone.r, tone.g, tone.b, 40), tone, 2.0f);
        Draw::circle(t, {cp.x + size.x - lw - 24.0f + 22.0f, cp.y + 136.0f}, 6.0f, tone);
        Draw::text(t, ctx.fonts.bold(), label, 23, {cp.x + size.x - lw - 24.0f + 38.0f, cp.y + 136.0f}, tone);

        Draw::text(t, ctx.fonts.bold(), Format::celsius(r.getCurrentTemp()), 54, {cp.x + 30.0f, cp.y + 160.0f}, p.text);
        Draw::text(t, ctx.fonts.regular(), "comfort " + Format::fixed(r.getComfortMin(), 0) + "-" +
                   Format::fixed(r.getComfortMax(), 0) + "°C", 22, {cp.x + 30.0f, cp.y + 206.0f}, p.textDim);

        Draw::text(t, ctx.fonts.bold(), Format::watts(r.getTotalPowerWatts()), 30, {cp.x + size.x - 30.0f, cp.y + 206.0f}, p.accentSoft,
                   Align::Right, 190.0f);

        int count = r.getDeviceCount();
        int show = count <= 6 ? count : 5;
        for (int i = 0; i < show; ++i) {
            const ElectricalDevice* d = r.getDeviceAt(i);
            Draw::circle(t, {cp.x + 52.0f + i * 70.0f, cp.y + 252.0f}, 28.0f, p.panelAlt);
            ctx.art.draw(t, p, DeviceKit::typeIndex(d->getDeviceType()), {cp.x + 52.0f + i * 70.0f, cp.y + 252.0f}, 50.0f,
                         d->getIsOn(), d->getDeviceId(), DeviceKit::getSetting(d));
        }
        if (count > show) {
            Draw::text(t, ctx.fonts.bold(), "+" + std::to_string(count - show), 24, {cp.x + 52.0f + show * 70.0f, cp.y + 252.0f},
                       p.textDim);
        }
    }

    void drawDeviceRow(sf::RenderTarget& t, int i, const Room& room, sf::Vector2f pp, sf::Vector2f ps) {
        const Palette& p = ctx.pal();
        const ElectricalDevice* dev = room.getDeviceAt(firstDevice + i);
        int type = DeviceKit::typeIndex(dev->getDeviceType());
        float y = pp.y + 366.0f + i * ROW_H;
        float x = pp.x + 28.0f;
        float w = ps.x - 56.0f;
        sf::Color fill = Palette::mixColor(p.panelAlt, p.panel, dev->getIsOn() ? 0.25f : 0.55f);
        Draw::rounded(t, {x, y}, {w, ROW_H - 16.0f}, 24.0f, fill, dev->getIsOn() ? Palette::mixColor(p.line, p.accent, 0.6f) : p.line, 2.0f);

        ctx.art.draw(t, p, type, {x + 78.0f, y + (ROW_H - 16.0f) / 2.0f}, 108.0f, dev->getIsOn(), dev->getDeviceId(),
                     DeviceKit::getSetting(dev));
        Draw::text(t, ctx.fonts.bold(), dev->getName(), 30, {x + 150.0f, y + 40.0f}, p.text, Align::Left, 330.0f);
        Draw::text(t, ctx.fonts.regular(), DeviceKit::typeName(type) + "  ·  ID " + std::to_string(dev->getDeviceId()), 22,
                   {x + 150.0f, y + 78.0f}, p.textDim, Align::Left, 330.0f);
        Draw::text(t, ctx.fonts.bold(), Format::watts(dev->calculatePower()), 26, {x + 150.0f, y + 106.0f},
                   dev->getIsOn() ? p.accentSoft : p.textDim, Align::Left, 330.0f);

        rowToggle[i].setPos({x + 500.0f, y + 40.0f});
        rowToggle[i].draw(t, p);

        double v = rowSlider[i].getValue();
        std::string valueText = DeviceKit::settingName(type) + "  " + Format::fixed(v, type == 0 ? 0 : (type >= 2 ? 0 : 0)) +
                                DeviceKit::settingUnit(type);
        Draw::text(t, ctx.fonts.regular(), valueText, 22, {x + 640.0f, y + 40.0f}, p.textDim, Align::Left, 250.0f);
        rowSlider[i].setGeometry({x + 650.0f, y + 96.0f}, 200.0f);
        rowSlider[i].draw(t, p);

        rowDelete[i].setRect({x + w - 78.0f, y + 29.0f}, {56.0f, 56.0f});
        rowDelete[i].draw(t, p, ctx.fonts);
        Icons::cross(t, {x + w - 50.0f, y + 57.0f}, 20.0f, 4.0f, p.bad);
    }

    void drawDetails(sf::RenderTarget& t) {
        const Palette& p = ctx.pal();
        sf::Vector2f pp = panelPos();
        sf::Vector2f ps = panelSize();
        RevealScope scope(t, stagger(3));
        drawCard(t, pp, ps);
        if (selectedRoom < 0) {
            Draw::text(t, ctx.fonts.bold(), "No room selected", 40, {pp.x + ps.x / 2.0f, pp.y + ps.y / 2.0f}, p.textDim, Align::Center);
            Draw::text(t, ctx.fonts.regular(), "Add a room to start placing devices.", 28, {pp.x + ps.x / 2.0f, pp.y + ps.y / 2.0f + 56.0f},
                       p.textDim, Align::Center);
            return;
        }
        const Room& room = ctx.model.current().getRoomAt(selectedRoom);

        Draw::text(t, ctx.fonts.bold(), room.getRoomName(), 48, {pp.x + 40.0f, pp.y + 62.0f}, p.text, Align::Left, ps.x - 80.0f);
        Draw::text(t, ctx.fonts.regular(), "Room " + std::to_string(room.getRoomId()) + "  ·  " +
                   std::to_string(room.getDeviceCount()) + " devices  ·  " + Format::watts(room.getTotalPowerWatts()), 26,
                   {pp.x + 40.0f, pp.y + 112.0f}, p.textDim, Align::Left, ps.x - 80.0f);

        float cy = pp.y + 218.0f;
        tempMinus.setRect({pp.x + 40.0f, cy - 40.0f}, {80.0f, 80.0f});
        tempPlus.setRect({pp.x + 400.0f, cy - 40.0f}, {80.0f, 80.0f});
        tempMinus.draw(t, p, ctx.fonts);
        tempPlus.draw(t, p, ctx.fonts);
        Icons::minus(t, {pp.x + 80.0f, cy}, 30.0f, 6.0f, p.text);
        Icons::plus(t, {pp.x + 440.0f, cy}, 30.0f, 6.0f, p.text);
        bool ok = room.isComfortable();
        Draw::text(t, ctx.fonts.bold(), Format::celsius(room.getCurrentTemp()), 52, {pp.x + 260.0f, cy - 6.0f},
                   ok ? p.text : p.bad, Align::Center);
        Draw::text(t, ctx.fonts.regular(), comfortLabel(room), 22, {pp.x + 260.0f, cy + 36.0f}, ok ? p.good : p.bad, Align::Center);

        Draw::text(t, ctx.fonts.regular(), "Comfort range", 22, {pp.x + 560.0f, cy - 22.0f}, p.textDim);
        Draw::text(t, ctx.fonts.bold(), Format::fixed(room.getComfortMin(), 1) + " - " + Format::fixed(room.getComfortMax(), 1) + "°C",
                   30, {pp.x + 560.0f, cy + 20.0f}, p.text);
        editClimate.setRect({pp.x + ps.x - 40.0f - 220.0f, cy - 38.0f}, {220.0f, 76.0f});
        editClimate.draw(t, p, ctx.fonts);

        Draw::line(t, {pp.x + 40.0f, pp.y + 288.0f}, {pp.x + ps.x - 40.0f, pp.y + 288.0f}, 2.0f, p.line);
        Draw::text(t, ctx.fonts.bold(), "Devices", 30, {pp.x + 40.0f, pp.y + 326.0f}, p.text);

        int count = room.getDeviceCount();
        if (count == 0) {
            Draw::text(t, ctx.fonts.regular(), "No devices in this room yet.", 30, {pp.x + ps.x / 2.0f, pp.y + 560.0f}, p.textDim,
                       Align::Center);
        }
        for (int i = 0; i < ROW_SLOTS && firstDevice + i < count; ++i) {
            RevealScope rowScope(t, Easing::outCubic((enterAge - 0.3f - i * 0.06f) / 0.45f), 30.0f);
            drawDeviceRow(t, i, room, pp, ps);
        }
        if (count > ROW_SLOTS) {
            Draw::text(t, ctx.fonts.regular(), "Scroll to see devices " + std::to_string(firstDevice + 1) + "-" +
                       std::to_string(firstDevice + (count - firstDevice < ROW_SLOTS ? count - firstDevice : ROW_SLOTS)) + " of " +
                       std::to_string(count), 23, {pp.x + 40.0f, pp.y + ps.y - 44.0f}, p.textDim);
        }
        addDeviceButton.setRect({pp.x + ps.x - 40.0f - 300.0f, pp.y + ps.y - 90.0f}, {300.0f, 68.0f});
        addDeviceButton.draw(t, p, ctx.fonts);
    }

public:
    RoomsScreen(Context& context, std::function<void()> addRoom, std::function<void()> addDevice,
                std::function<void()> editClimateFn)
        : Screen(context), selectedRoom(0), page(0), firstDevice(0),
          tempMinus("", ButtonStyle::Ghost, 30), tempPlus("", ButtonStyle::Ghost, 30),
          editClimate("Edit climate", ButtonStyle::Ghost, 26), addDeviceButton("Add device", ButtonStyle::Primary, 28),
          prevPage("", ButtonStyle::Ghost, 26), nextPage("", ButtonStyle::Ghost, 26),
          onAddRoom(addRoom), onAddDevice(addDevice), onEditClimate(editClimateFn) {
        for (int i = 0; i < PAGE_SLOTS; ++i) slotHover[i] = AnimatedValue(0.0f, 14.0f);
        for (int i = 0; i < ROW_SLOTS; ++i) {
            rowDelete[i] = Button("", ButtonStyle::Ghost, 24);
        }
    }

    int selected() const { return selectedRoom; }

    void onEnter() override {
        Screen::onEnter();
        firstDevice = 0;
    }

    void update(float dt, const Pointer& ptr) override {
        if (!ctx.model.hasBuilding()) return;
        clampState();
        for (int s = 0; s < PAGE_SLOTS; ++s) {
            int entry = page * PAGE_SLOTS + s;
            bool over = entry < totalEntries() && Draw::inside(ptr.pos, slotPos(s), {CARD_W, CARD_H});
            slotHover[s].set(over ? 1.0f : 0.0f);
            slotHover[s].update(dt);
        }
        float py = Layout::TOP + 3.0f * (CARD_H + GAP) + 6.0f;
        prevPage.setRect({Layout::LEFT, py}, {84.0f, 70.0f});
        nextPage.setRect({Layout::LEFT + 270.0f, py}, {84.0f, 70.0f});
        prevPage.setEnabled(page > 0);
        nextPage.setEnabled(page < pageCount() - 1);
        prevPage.update(dt, ptr);
        nextPage.update(dt, ptr);
        tempMinus.update(dt, ptr);
        tempPlus.update(dt, ptr);
        editClimate.update(dt, ptr);
        addDeviceButton.update(dt, ptr);
        addDeviceButton.setEnabled(selectedRoom >= 0);

        if (selectedRoom < 0) return;
        const Room& room = ctx.model.current().getRoomAt(selectedRoom);
        int roomIdx = selectedRoom;
        for (int i = 0; i < ROW_SLOTS; ++i) {
            if (firstDevice + i >= room.getDeviceCount()) continue;
            syncRow(i, firstDevice + i, room);
            rowToggle[i].update(dt, ptr);
            rowDelete[i].update(dt, ptr);
            if (rowSlider[i].update(dt, ptr)) {
                bool was = ctx.model.isOptimized();
                try {
                    ctx.model.setDeviceSetting(roomIdx, firstDevice + i, rowSlider[i].getValue());
                } catch (const std::exception& e) {
                    ctx.toasts.error(e.what());
                }
                afterEdit(was);
            }
        }
    }

    void handle(const Input& in) override {
        if (!ctx.model.hasBuilding()) return;
        clampState();
        bool was = ctx.model.isOptimized();

        if (prevPage.handle(in)) page--;
        if (nextPage.handle(in)) page++;

        if (in.leftPressed) {
            for (int s = 0; s < PAGE_SLOTS; ++s) {
                int entry = page * PAGE_SLOTS + s;
                if (entry >= totalEntries()) continue;
                if (!Draw::inside(in.mouse, slotPos(s), {CARD_W, CARD_H})) continue;
                if (entry == ctx.model.current().getRoomCount()) {
                    if (onAddRoom) onAddRoom();
                } else {
                    selectedRoom = entry;
                    firstDevice = 0;
                }
            }
        }

        if (selectedRoom < 0) return;
        const Room& room = ctx.model.current().getRoomAt(selectedRoom);
        try {
            if (tempMinus.handle(in)) ctx.model.nudgeRoomTemp(selectedRoom, -0.5);
            if (tempPlus.handle(in)) ctx.model.nudgeRoomTemp(selectedRoom, 0.5);
        } catch (const std::exception& e) {
            ctx.toasts.error(e.what());
        }
        if (editClimate.handle(in) && onEditClimate) onEditClimate();
        if (addDeviceButton.handle(in) && onAddDevice) onAddDevice();

        if (in.wheel != 0.0f && Draw::inside(in.mouse, panelPos(), panelSize())) {
            firstDevice -= in.wheel > 0 ? 1 : -1;
            clampState();
        }

        int removeId = -1;
        for (int i = 0; i < ROW_SLOTS; ++i) {
            if (firstDevice + i >= room.getDeviceCount()) continue;
            rowSlider[i].handle(in);
            if (rowToggle[i].handle(in)) {
                try {
                    ctx.model.setDeviceOn(selectedRoom, firstDevice + i, rowToggle[i].getValue());
                } catch (const std::exception& e) {
                    ctx.toasts.error(e.what());
                }
            }
            if (rowDelete[i].handle(in)) removeId = room.getDeviceAt(firstDevice + i)->getDeviceId();
        }
        if (removeId >= 0) {
            try {
                ctx.model.removeDevice(selectedRoom, removeId);
                ctx.toasts.success("Device removed.");
            } catch (const std::exception& e) {
                ctx.toasts.error(e.what());
            }
        }
        afterEdit(was);
    }

    void draw(sf::RenderTarget& t) override {
        const Palette& p = ctx.pal();
        drawHeader(t, "Rooms & Devices", "Select a room, switch devices and tune their settings");
        if (!ctx.model.hasBuilding()) {
            drawEmpty(t, "No building yet", "Create or load a building from the Data tab first.");
            return;
        }
        clampState();
        for (int s = 0; s < PAGE_SLOTS; ++s) {
            int entry = page * PAGE_SLOTS + s;
            if (entry < totalEntries()) drawRoomCard(t, s, entry);
        }
        prevPage.draw(t, p, ctx.fonts);
        nextPage.draw(t, p, ctx.fonts);
        float pagerY = Layout::TOP + 3.0f * (CARD_H + GAP) + 41.0f;
        Icons::chevron(t, {Layout::LEFT + 42.0f, pagerY}, 28.0f, 6.0f, prevPage.isEnabled() ? p.text : p.textDim, false);
        Icons::chevron(t, {Layout::LEFT + 312.0f, pagerY}, 28.0f, 6.0f, nextPage.isEnabled() ? p.text : p.textDim, true);
        Draw::text(t, ctx.fonts.bold(), "Page " + std::to_string(page + 1) + " / " + std::to_string(pageCount()), 26,
                   {Layout::LEFT + 190.0f, Layout::TOP + 3.0f * (CARD_H + GAP) + 41.0f}, p.textDim, Align::Center);
        drawDetails(t);
    }
};

#endif
