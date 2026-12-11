#ifndef GUI_ANIMATEDVALUE_H
#define GUI_ANIMATEDVALUE_H

#include <cmath>

class AnimatedValue {
private:
    float current;
    float target;
    float rate;

public:
    AnimatedValue(float start = 0.0f, float rate = 10.0f)
        : current(start), target(start), rate(rate) {
    }

    void set(float value) { target = value; }

    void snap(float value) {
        current = value;
        target = value;
    }

    void update(float dt) {
        current += (target - current) * (1.0f - std::exp(-rate * dt));
        if (std::fabs(target - current) < 0.0005f * (1.0f + std::fabs(target))) {
            current = target;
        }
    }

    float get() const { return current; }
    float goal() const { return target; }
    bool settled() const { return current == target; }
};

#endif
