#ifndef GUI_GUIAPP_H
#define GUI_GUIAPP_H

#include <optional>
#include "Context.h"
#include "Parse.h"
#include "Background.h"
#include "Sidebar.h"
#include "DashboardScreen.h"
#include "RoomsScreen.h"
#include "OptimizeScreen.h"
#include "DataScreen.h"

class GuiApp {
private:
    static const int SCREEN_COUNT = 4;

    AppModel model;
    Theme theme;
    FontBank fonts;
    ToastCenter toasts;
    Modal modal;
    DeviceArt art;
    Context ctx;
    Background background;
    Sidebar sidebar;
    Screen* screens[SCREEN_COUNT];
    RoomsScreen* roomsScreen;
    int active;

    sf::RenderWindow window;
    sf::View canvasView;
    bool fullscreen;
    sf::Vector2f lastMouse;

    static sf::Vector2u pickWindowSize() {
        sf::Vector2u desk = sf::VideoMode::getDesktopMode().size;
        float w = 2560.0f;
        float h = 1440.0f;
        float fit = std::fmin(desk.x * 0.92f / w, desk.y * 0.88f / h);
        if (fit > 1.0f) fit = 1.0f;
        return {static_cast<unsigned>(w * fit), static_cast<unsigned>(h * fit)};
    }

    void createWindow(bool full) {
        sf::ContextSettings settings;
        settings.antiAliasingLevel = 8;
        if (full) {
            window.create(sf::VideoMode::getDesktopMode(), "Smart Building Energy Management System", sf::Style::None,
                          sf::State::Fullscreen, settings);
        } else {
            window.create(sf::VideoMode(pickWindowSize()), "Smart Building Energy Management System", sf::Style::Default,
                          sf::State::Windowed, settings);
        }
        window.setFramerateLimit(60);
        fullscreen = full;
        updateView();
    }

    void updateView() {
        sf::Vector2u ws = window.getSize();
        float sx = ws.x / Layout::CANVAS_W;
        float sy = ws.y / Layout::CANVAS_H;
        float s = std::fmin(sx, sy);
        float vw = Layout::CANVAS_W * s / ws.x;
        float vh = Layout::CANVAS_H * s / ws.y;
        canvasView = sf::View(sf::FloatRect({0.0f, 0.0f}, {Layout::CANVAS_W, Layout::CANVAS_H}));
        canvasView.setViewport(sf::FloatRect({(1.0f - vw) / 2.0f, (1.0f - vh) / 2.0f}, {vw, vh}));
    }

    sf::Vector2f mapPoint(sf::Vector2i px) const { return window.mapPixelToCoords(px, canvasView); }

    void switchTo(int index) {
        if (index < 0 || index >= SCREEN_COUNT || index == active) return;
        active = index;
        sidebar.select(index);
        screens[active]->onEnter();
    }

    bool parseOn(const std::string& raw) const {
        std::string s = Parse::trim(raw);
        for (std::size_t i = 0; i < s.size(); ++i) s[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(s[i])));
        if (s == "on" || s == "yes" || s == "y" || s == "1" || s == "true") return true;
        if (s == "off" || s == "no" || s == "n" || s == "0" || s == "false") return false;
        throw std::runtime_error("Start state must be on or off.");
    }

    void openNewBuilding() {
        modal.open("New building", "Create");
        modal.addField("Building ID", "1", true);
        modal.addField("Building name", "", false);
        modal.addField("Electricity rate per kWh", "0.20", true);
        modal.begin([this](const Modal& m) {
            int id = Parse::integer(m.value(0), "Building ID", 1, 999999);
            std::string name = Parse::name(m.value(1), "Building name");
            double rate = Parse::real(m.value(2), "Electricity rate", 0.0, 1000000.0);
            model.createBuilding(id, name, rate);
            toasts.success("Building '" + name + "' created. Add rooms next.");
            switchTo(1);
        });
    }

    void loadDefaultFiles() {
        try {
            model.loadFromFiles(model.buildingPath(), model.devicesPath());
            toasts.success("Building loaded.");
        } catch (const std::exception& e) {
            toasts.error(e.what());
            switchTo(3);
        }
    }

    void openAddRoom() {
        if (!model.hasBuilding()) {
            toasts.error("Create or load a building first.");
            return;
        }
        modal.open("Add room", "Add room");
        modal.addField("Room ID", std::to_string(model.nextRoomId()), true);
        modal.addField("Room name", "", false);
        modal.addField("Current temperature (C)", "22", true);
        modal.addField("Comfort minimum (C)", "20", true);
        modal.addField("Comfort maximum (C)", "26", true);
        modal.begin([this](const Modal& m) {
            int id = Parse::integer(m.value(0), "Room ID", 1, 999999);
            std::string name = Parse::name(m.value(1), "Room name");
            double temp = Parse::real(m.value(2), "Temperature", -50.0, 80.0);
            double lo = Parse::real(m.value(3), "Comfort minimum", -50.0, 80.0);
            double hi = Parse::real(m.value(4), "Comfort maximum", -50.0, 80.0);
            model.addRoom(id, name, temp, lo, hi);
            toasts.success("Room '" + name + "' added.");
        });
    }

    void openAddDevice() {
        int room = roomsScreen->selected();
        if (!model.hasBuilding() || room < 0) {
            toasts.error("Select a room first.");
            return;
        }
        modal.open("Add device to " + model.current().getRoomAt(room).getRoomName(), "Add device");
        modal.addField("Device ID", std::to_string(model.nextDeviceId()), true);
        modal.addField("Device name", "", false);
        modal.addField("Power rating (W)", "60", true);
        modal.addField("Brightness", "70", true);
        modal.addField("Start state (on / off)", "on", false);

        std::string names[DeviceKit::TYPE_COUNT];
        std::string settingLabels[DeviceKit::TYPE_COUNT];
        std::string settingValues[DeviceKit::TYPE_COUNT];
        std::string powerValues[DeviceKit::TYPE_COUNT];
        for (int i = 0; i < DeviceKit::TYPE_COUNT; ++i) {
            names[i] = DeviceKit::typeName(i);
            settingLabels[i] = DeviceKit::settingName(i) + " (" + Format::fixed(DeviceKit::settingMin(i), 0) + "-" +
                               Format::fixed(DeviceKit::settingMax(i), 0) + DeviceKit::settingUnit(i) + ")";
            settingValues[i] = Format::fixed(DeviceKit::settingDefault(i), 0);
            powerValues[i] = Format::fixed(DeviceKit::powerDefault(i), 0);
        }
        modal.setChoices(DeviceKit::TYPE_COUNT, names);
        modal.bindChoiceToField(2, nullptr, powerValues);
        modal.bindChoiceToField(3, settingLabels, settingValues);
        modal.begin([this, room](const Modal& m) {
            int type = m.selectedChoice();
            int id = Parse::integer(m.value(0), "Device ID", 1, 999999);
            std::string name = Parse::name(m.value(1), "Device name");
            double power = Parse::real(m.value(2), "Power rating", 0.001, 1000000.0);
            double setting = Parse::real(m.value(3), DeviceKit::settingName(type), DeviceKit::settingMin(type),
                                         DeviceKit::settingMax(type));
            bool on = parseOn(m.value(4));
            model.addDevice(room, type, id, name, power, setting, on);
            toasts.success(DeviceKit::typeName(type) + " '" + name + "' added.");
        });
    }

    void openEditClimate() {
        int room = roomsScreen->selected();
        if (!model.hasBuilding() || room < 0) return;
        const Room& r = model.current().getRoomAt(room);
        modal.open("Climate of " + r.getRoomName(), "Apply");
        modal.addField("Current temperature (C)", Format::fixed(r.getCurrentTemp(), 1), true);
        modal.addField("Comfort minimum (C)", Format::fixed(r.getComfortMin(), 1), true);
        modal.addField("Comfort maximum (C)", Format::fixed(r.getComfortMax(), 1), true);
        modal.begin([this, room](const Modal& m) {
            double temp = Parse::real(m.value(0), "Temperature", -50.0, 80.0);
            double lo = Parse::real(m.value(1), "Comfort minimum", -50.0, 80.0);
            double hi = Parse::real(m.value(2), "Comfort maximum", -50.0, 80.0);
            bool was = model.isOptimized();
            model.updateRoom(room, temp, lo, hi);
            toasts.success("Climate updated.");
            if (was) toasts.info("Comparison cleared because the building changed.");
        });
    }

    void openRuntime() {
        modal.open("Simulation runtime", "Apply");
        modal.addField("Hours (0.1 - 24)", Format::fixed(model.runtime(), 1), true);
        modal.begin([this](const Modal& m) {
            model.setRuntime(Parse::real(m.value(0), "Runtime", 0.1, 24.0));
            toasts.success("Runtime updated.");
        });
    }

    void deliver(const Input& in) {
        if (modal.isOpen()) {
            modal.handle(in);
            return;
        }
        bool themeChanged = false;
        int picked = sidebar.handle(in, themeChanged);
        if (themeChanged) theme.toggle();
        if (picked >= 0) {
            switchTo(picked);
            return;
        }
        screens[active]->handle(in);
    }

    Input translate(const sf::Event& e) {
        Input in;
        in.mouse = lastMouse;
        if (const auto* moved = e.getIf<sf::Event::MouseMoved>()) {
            lastMouse = mapPoint(moved->position);
            in.mouse = lastMouse;
        } else if (const auto* press = e.getIf<sf::Event::MouseButtonPressed>()) {
            lastMouse = mapPoint(press->position);
            in.mouse = lastMouse;
            in.leftPressed = press->button == sf::Mouse::Button::Left;
        } else if (const auto* release = e.getIf<sf::Event::MouseButtonReleased>()) {
            lastMouse = mapPoint(release->position);
            in.mouse = lastMouse;
            in.leftReleased = release->button == sf::Mouse::Button::Left;
        } else if (const auto* wheel = e.getIf<sf::Event::MouseWheelScrolled>()) {
            lastMouse = mapPoint(wheel->position);
            in.mouse = lastMouse;
            in.wheel = wheel->delta;
        } else if (const auto* text = e.getIf<sf::Event::TextEntered>()) {
            in.typed = text->unicode;
        } else if (const auto* key = e.getIf<sf::Event::KeyPressed>()) {
            in.keyEnter = key->code == sf::Keyboard::Key::Enter;
            in.keyEscape = key->code == sf::Keyboard::Key::Escape;
            in.keyTab = key->code == sf::Keyboard::Key::Tab;
            in.keyBackspace = key->code == sf::Keyboard::Key::Backspace;
            in.keyShift = key->shift;
        }
        return in;
    }

    void handleEvent(const sf::Event& e) {
        if (e.is<sf::Event::Closed>()) {
            window.close();
            return;
        }
        if (e.is<sf::Event::Resized>()) {
            updateView();
            return;
        }
        if (const auto* key = e.getIf<sf::Event::KeyPressed>()) {
            if (key->code == sf::Keyboard::Key::F11) {
                createWindow(!fullscreen);
                return;
            }
        }
        deliver(translate(e));
    }

    void update(float dt) {
        theme.update(dt);
        background.update(dt);
        art.tick(dt);
        toasts.update(dt);

        Pointer real;
        real.pos = mapPoint(sf::Mouse::getPosition(window));
        real.down = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        Pointer away;
        away.pos = {-5000.0f, -5000.0f};
        away.down = real.down;
        const Pointer& ptr = modal.isOpen() ? away : real;

        sidebar.update(dt, ptr);
        screens[active]->advanceEnter(dt);
        screens[active]->update(dt, ptr);
        modal.update(dt, real);
    }

    void render() {
        const Palette& p = theme.p();
        window.clear(p.bg);
        window.setView(canvasView);
        background.draw(window, p, theme.lightness());
        screens[active]->draw(window);
        sidebar.draw(window);
        toasts.draw(window, p, fonts, ctx.canvas);
        modal.draw(window, p, fonts);
        window.display();
    }

public:
    GuiApp()
        : ctx{model, theme, fonts, toasts, modal, art, {Layout::CANVAS_W, Layout::CANVAS_H}},
          sidebar(ctx), roomsScreen(nullptr), active(0), fullscreen(false), lastMouse(0, 0) {
        for (int i = 0; i < SCREEN_COUNT; ++i) screens[i] = nullptr;
        modal.setCanvas({Layout::CANVAS_W, Layout::CANVAS_H});

        screens[0] = new DashboardScreen(ctx, [this]() { openNewBuilding(); }, [this]() { loadDefaultFiles(); });
        roomsScreen = new RoomsScreen(ctx, [this]() { openAddRoom(); }, [this]() { openAddDevice(); },
                                      [this]() { openEditClimate(); });
        screens[1] = roomsScreen;
        screens[2] = new OptimizeScreen(ctx, [this]() { openRuntime(); });
        screens[3] = new DataScreen(ctx, [this]() { openNewBuilding(); });
    }

    ~GuiApp() {
        for (int i = 0; i < SCREEN_COUNT; ++i) delete screens[i];
    }

    GuiApp(const GuiApp&) = delete;
    GuiApp& operator=(const GuiApp&) = delete;

    bool start() {
        if (!fonts.load()) return false;
        createWindow(false);
        try {
            model.loadFromFiles(model.buildingPath(), model.devicesPath());
            toasts.success("Loaded '" + model.current().getBuildingName() + "'.");
        } catch (const std::exception&) {
            toasts.info("No saved building found. Create one to begin.");
        }
        screens[active]->onEnter();
        return true;
    }

    void run() {
        sf::Clock clock;
        while (window.isOpen()) {
            while (const std::optional<sf::Event> e = window.pollEvent()) {
                handleEvent(*e);
                if (!window.isOpen()) return;
            }
            float dt = clock.restart().asSeconds();
            if (dt > 0.05f) dt = 0.05f;
            update(dt);
            render();
        }
    }

};

#endif
