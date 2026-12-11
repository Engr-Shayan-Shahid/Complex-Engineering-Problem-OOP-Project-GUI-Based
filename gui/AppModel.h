#ifndef GUI_APPMODEL_H
#define GUI_APPMODEL_H

#include <string>
#include <stdexcept>
#include "../Building.h"
#include "../DataLogger.h"
#include "DeviceKit.h"
#include "OutputSilencer.h"
#include "Format.h"

struct BuildingStats {
    double powerW = 0.0;
    double energyKWh = 0.0;
    double cost = 0.0;
    double avgTemp = 0.0;
    int rooms = 0;
    int devices = 0;
    int devicesOn = 0;
    int comfortable = 0;
};

class AppModel {
private:
    static const int LOG_SIZE = 9;

    Building* building;
    Building* snapshot;
    double runtimeHours;
    std::string buildingFile;
    std::string devicesFile;
    std::string resultsFile;
    std::string logLines[LOG_SIZE];
    int logCount;
    bool dirty;

    void requireBuilding() const {
        if (building == nullptr) throw std::runtime_error("No building loaded. Create or load one first.");
    }

    void requireRoom(int roomIndex) const {
        requireBuilding();
        if (roomIndex < 0 || roomIndex >= building->getRoomCount()) throw std::runtime_error("Room not found.");
    }

    void dropSnapshot() {
        delete snapshot;
        snapshot = nullptr;
    }

    bool deviceIdUsed(int id) const {
        if (building == nullptr) return false;
        for (int r = 0; r < building->getRoomCount(); ++r) {
            const Room& room = building->getRoomAt(r);
            for (int d = 0; d < room.getDeviceCount(); ++d) {
                if (room.getDeviceAt(d)->getDeviceId() == id) return true;
            }
        }
        return false;
    }

    void edited() {
        dirty = true;
        if (snapshot != nullptr) {
            dropSnapshot();
            note("Optimization comparison cleared because the building was edited.");
        }
    }

public:
    AppModel()
        : building(nullptr), snapshot(nullptr), runtimeHours(1.0), buildingFile("building.txt"),
          devicesFile("devices.txt"), resultsFile("simulation_results.txt"), logCount(0), dirty(false) {
    }

    ~AppModel() {
        delete building;
        delete snapshot;
    }

    AppModel(const AppModel&) = delete;
    AppModel& operator=(const AppModel&) = delete;

    void note(const std::string& line) {
        for (int i = LOG_SIZE - 1; i > 0; --i) logLines[i] = logLines[i - 1];
        logLines[0] = line;
        if (logCount < LOG_SIZE) ++logCount;
    }

    int noteCount() const { return logCount; }
    const std::string& noteAt(int i) const { return logLines[i]; }

    bool hasBuilding() const { return building != nullptr; }
    bool isOptimized() const { return snapshot != nullptr; }
    bool isDirty() const { return dirty; }
    const Building& current() const { return *building; }
    const Building& baseline() const { return *snapshot; }
    double runtime() const { return runtimeHours; }
    const std::string& buildingPath() const { return buildingFile; }
    const std::string& devicesPath() const { return devicesFile; }
    const std::string& resultsPath() const { return resultsFile; }

    void setPaths(const std::string& bf, const std::string& df) {
        buildingFile = bf;
        devicesFile = df;
    }

    void setRuntime(double hours) {
        if (hours < 0.1 || hours > 24.0) throw std::runtime_error("Runtime must be between 0.1 and 24 hours.");
        runtimeHours = hours;
        note("Simulation runtime set to " + Format::fixed(hours, 1) + " h.");
    }

    int nextRoomId() const {
        int best = 0;
        if (building != nullptr) {
            for (int i = 0; i < building->getRoomCount(); ++i) {
                if (building->getRoomAt(i).getRoomId() > best) best = building->getRoomAt(i).getRoomId();
            }
        }
        return best + 1;
    }

    int nextDeviceId() const {
        int best = 0;
        if (building != nullptr) {
            for (int r = 0; r < building->getRoomCount(); ++r) {
                const Room& room = building->getRoomAt(r);
                for (int d = 0; d < room.getDeviceCount(); ++d) {
                    if (room.getDeviceAt(d)->getDeviceId() > best) best = room.getDeviceAt(d)->getDeviceId();
                }
            }
        }
        return best + 1;
    }

    void createBuilding(int id, const std::string& name, double rate) {
        Building* fresh = new Building(id, name, rate);
        dropSnapshot();
        delete building;
        building = fresh;
        dirty = true;
        note("Created building '" + name + "'.");
    }

    void loadFromFiles(const std::string& bf, const std::string& df) {
        DataLogger logger(bf, df, resultsFile);
        Building loaded = logger.loadBuilding();
        Building* fresh = new Building(loaded);
        dropSnapshot();
        delete building;
        building = fresh;
        buildingFile = bf;
        devicesFile = df;
        dirty = false;
        note("Loaded '" + building->getBuildingName() + "' from " + bf + " and " + df + ".");
    }

    void saveToFiles(const std::string& bf, const std::string& df) {
        requireBuilding();
        DataLogger logger(bf, df, resultsFile);
        logger.saveBuilding(*building);
        buildingFile = bf;
        devicesFile = df;
        dirty = false;
        note("Saved building to " + bf + " and " + df + ".");
    }

    void exportResults() {
        requireBuilding();
        DataLogger logger(buildingFile, devicesFile, resultsFile);
        logger.clearResults();
        if (snapshot != nullptr) {
            logger.appendScenario(*snapshot, "BASELINE", runtimeHours);
            logger.appendScenario(*building, "OPTIMIZED", runtimeHours);
        } else {
            logger.appendScenario(*building, "CURRENT", runtimeHours);
        }
        logger.exportSummary(*building, runtimeHours);
        note("Exported results to " + resultsFile + ".");
    }

    void addRoom(int id, const std::string& name, double temp, double lo, double hi) {
        requireBuilding();
        for (int i = 0; i < building->getRoomCount(); ++i) {
            if (building->getRoomAt(i).getRoomId() == id) throw std::runtime_error("Room ID already exists.");
        }
        building->addRoom(Room(id, name, temp, lo, hi));
        edited();
        note("Added room '" + name + "'.");
    }

    void updateRoom(int roomIndex, double temp, double lo, double hi) {
        requireRoom(roomIndex);
        Room& room = building->getRoomAt(roomIndex);
        room.setComfortRange(lo, hi);
        room.setCurrentTemp(temp);
        edited();
        note("Updated climate of '" + room.getRoomName() + "'.");
    }

    void nudgeRoomTemp(int roomIndex, double delta) {
        requireRoom(roomIndex);
        Room& room = building->getRoomAt(roomIndex);
        room.setCurrentTemp(room.getCurrentTemp() + delta);
        edited();
    }

    void addDevice(int roomIndex, int type, int id, const std::string& name, double power, double setting, bool on) {
        requireRoom(roomIndex);
        if (deviceIdUsed(id)) throw std::runtime_error("Device ID already exists.");
        ElectricalDevice* dev = DeviceKit::create(type, id, name, power, setting);
        if (on) dev->turnOn();
        building->getRoomAt(roomIndex).addDevice(dev);
        edited();
        note("Added " + DeviceKit::typeName(type) + " '" + name + "' to '" + building->getRoomAt(roomIndex).getRoomName() + "'.");
    }

    void removeDevice(int roomIndex, int deviceId) {
        requireRoom(roomIndex);
        Room& room = building->getRoomAt(roomIndex);
        if (!room.removeDeviceById(deviceId)) throw std::runtime_error("Device not found.");
        edited();
        note("Removed device " + std::to_string(deviceId) + " from '" + room.getRoomName() + "'.");
    }

    void setDeviceOn(int roomIndex, int deviceIndex, bool on) {
        requireRoom(roomIndex);
        ElectricalDevice* dev = building->getRoomAt(roomIndex).getDeviceAt(deviceIndex);
        if (dev == nullptr) throw std::runtime_error("Device not found.");
        if (on) dev->turnOn();
        else dev->turnOff();
        edited();
    }

    void setDeviceSetting(int roomIndex, int deviceIndex, double value) {
        requireRoom(roomIndex);
        ElectricalDevice* dev = building->getRoomAt(roomIndex).getDeviceAt(deviceIndex);
        if (dev == nullptr) throw std::runtime_error("Device not found.");
        DeviceKit::setSetting(dev, value);
        edited();
    }

    void optimize() {
        requireBuilding();
        if (building->getRoomCount() == 0) throw std::runtime_error("Add at least one room before optimizing.");
        if (snapshot != nullptr) throw std::runtime_error("Already optimized. Reset to baseline first.");
        snapshot = new Building(*building);
        try {
            OutputSilencer quiet;
            building->runOptimization(runtimeHours);
        } catch (...) {
            dropSnapshot();
            throw;
        }
        dirty = true;
        note("Optimization applied: lights dimmed, fans slowed.");
    }

    void resetToBaseline() {
        requireBuilding();
        if (snapshot == nullptr) throw std::runtime_error("Nothing to reset. Run the optimization first.");
        *building = *snapshot;
        dropSnapshot();
        note("Reset to baseline settings.");
    }

    BuildingStats stats() const {
        BuildingStats s;
        if (building == nullptr) return s;
        s.powerW = building->getTotalPowerWatts();
        s.energyKWh = building->calculateEnergyKWh(runtimeHours);
        s.cost = building->calculateCost(runtimeHours);
        s.rooms = building->getRoomCount();
        s.comfortable = building->getComfortableRoomCount();
        double tempSum = 0.0;
        for (int r = 0; r < building->getRoomCount(); ++r) {
            const Room& room = building->getRoomAt(r);
            tempSum += room.getCurrentTemp();
            s.devices += room.getDeviceCount();
            for (int d = 0; d < room.getDeviceCount(); ++d) {
                if (room.getDeviceAt(d)->getIsOn()) ++s.devicesOn;
            }
        }
        if (s.rooms > 0) s.avgTemp = tempSum / s.rooms;
        return s;
    }

    double powerByType(const Building& b, int type) const {
        double total = 0.0;
        for (int r = 0; r < b.getRoomCount(); ++r) {
            const Room& room = b.getRoomAt(r);
            for (int d = 0; d < room.getDeviceCount(); ++d) {
                const ElectricalDevice* dev = room.getDeviceAt(d);
                if (dev->getDeviceType() == DeviceKit::typeKey(type)) total += dev->calculatePower();
            }
        }
        return total;
    }
};

#endif
