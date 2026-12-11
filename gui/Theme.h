#ifndef GUI_THEME_H
#define GUI_THEME_H

#include "Palette.h"
#include "AnimatedValue.h"

class Theme {
private:
    Palette darkPalette;
    Palette lightPalette;
    Palette currentPalette;
    AnimatedValue blend;
    bool darkMode;

public:
    Theme()
        : darkPalette(Palette::dark()),
          lightPalette(Palette::light()),
          currentPalette(Palette::dark()),
          blend(0.0f, 7.0f),
          darkMode(true) {
    }

    void toggle() {
        darkMode = !darkMode;
        blend.set(darkMode ? 0.0f : 1.0f);
    }

    void update(float dt) {
        blend.update(dt);
        currentPalette = Palette::mix(darkPalette, lightPalette, blend.get());
    }

    const Palette& p() const { return currentPalette; }
    bool isDark() const { return darkMode; }
    float lightness() const { return blend.get(); }
};

#endif
