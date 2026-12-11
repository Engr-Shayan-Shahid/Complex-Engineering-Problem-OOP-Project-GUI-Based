#ifndef GUI_DEVICEKIT_H
#define GUI_DEVICEKIT_H

#include <string>
#include "../ElectricalDevice.h"
#include "../Light.h"
#include "../Fan.h"
#include "../AirConditioner.h"
#include "../Heater.h"

class DeviceKit {
public:
    static const int TYPE_COUNT = 4;

    static std::string typeName(int index) {
        const char* names[TYPE_COUNT] = {"Light", "Fan", "Air Conditioner", "Heater"};
        return names[index];
    }

    static std::string typeKey(int index) {
        const char* keys[TYPE_COUNT] = {"LIGHT", "FAN", "AC", "HEATER"};
        return keys[index];
    }

    static int typeIndex(const std::string& key) {
        for (int i = 0; i < TYPE_COUNT; ++i) {
            if (typeKey(i) == key) return i;
        }
        return 0;
    }

    static std::string settingName(int index) {
        const char* names[TYPE_COUNT] = {"Brightness", "Fan speed", "Target temp", "Target temp"};
        return names[index];
    }

    static std::string settingUnit(int index) {
        const char* units[TYPE_COUNT] = {"%", "", "°C", "°C"};
        return units[index];
    }

    static double settingMin(int index) {
        const double v[TYPE_COUNT] = {0.0, 1.0, 16.0, 15.0};
        return v[index];
    }

    static double settingMax(int index) {
        const double v[TYPE_COUNT] = {100.0, 3.0, 30.0, 35.0};
        return v[index];
    }

    static double settingStep(int index) {
        const double v[TYPE_COUNT] = {5.0, 1.0, 1.0, 1.0};
        return v[index];
    }

    static double settingDefault(int index) {
        const double v[TYPE_COUNT] = {70.0, 2.0, 22.0, 22.0};
        return v[index];
    }

    static double powerDefault(int index) {
        const double v[TYPE_COUNT] = {60.0, 75.0, 1500.0, 1200.0};
        return v[index];
    }

    static double getSetting(const ElectricalDevice* d) {
        if (const Light* l = dynamic_cast<const Light*>(d)) return l->getbrightness();
        if (const Fan* f = dynamic_cast<const Fan*>(d)) return f->getspeed();
        if (const AirConditioner* a = dynamic_cast<const AirConditioner*>(d)) return a->gettargettemp();
        if (const Heater* h = dynamic_cast<const Heater*>(d)) return h->gettargettemp();
        return 0.0;
    }

    static void setSetting(ElectricalDevice* d, double value) {
        if (Light* l = dynamic_cast<Light*>(d)) l->setbrightness(static_cast<int>(value));
        else if (Fan* f = dynamic_cast<Fan*>(d)) f->setspeed(static_cast<int>(value));
        else if (AirConditioner* a = dynamic_cast<AirConditioner*>(d)) a->settargettemp(value);
        else if (Heater* h = dynamic_cast<Heater*>(d)) h->settargettemp(value);
    }

    static ElectricalDevice* create(int index, int id, const std::string& name, double power, double setting) {
        switch (index) {
            case 0: return new Light(id, name, power, static_cast<int>(setting));
            case 1: return new Fan(id, name, power, static_cast<int>(setting));
            case 2: return new AirConditioner(id, name, power, setting);
            default: return new Heater(id, name, power, setting);
        }
    }
};

#endif
