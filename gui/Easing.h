#ifndef GUI_EASING_H
#define GUI_EASING_H

#include <cmath>

class Easing {
public:
    static float clamp01(float t) {
        if (t < 0.0f) return 0.0f;
        if (t > 1.0f) return 1.0f;
        return t;
    }

    static float outCubic(float t) {
        t = clamp01(t);
        float u = 1.0f - t;
        return 1.0f - u * u * u;
    }

    static float inOutCubic(float t) {
        t = clamp01(t);
        if (t < 0.5f) return 4.0f * t * t * t;
        float u = -2.0f * t + 2.0f;
        return 1.0f - u * u * u / 2.0f;
    }

    static float outBack(float t) {
        t = clamp01(t);
        const float c1 = 1.70158f;
        const float c3 = c1 + 1.0f;
        float u = t - 1.0f;
        return 1.0f + c3 * u * u * u + c1 * u * u;
    }
};

#endif
