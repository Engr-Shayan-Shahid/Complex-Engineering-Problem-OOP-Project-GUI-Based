#ifndef GUI_FONTBANK_H
#define GUI_FONTBANK_H

#include <SFML/Graphics.hpp>
#include <filesystem>
#include <string>

class FontBank {
private:
    sf::Font regularFont;
    sf::Font boldFont;
    bool ready;

    static bool tryOpen(sf::Font& font, const char* const* paths, int count) {
        for (int i = 0; i < count; ++i) {
            if (!std::filesystem::exists(paths[i])) continue;
            if (font.openFromFile(paths[i])) return true;
        }
        return false;
    }

public:
    FontBank() : ready(false) {}

    bool load() {
        const char* regularPaths[] = {
            "assets/font.ttf",
            "C:/Windows/Fonts/segoeui.ttf",
            "C:/Windows/Fonts/arial.ttf",
            "arial.ttf",
            "/System/Library/Fonts/Helvetica.ttc",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
            "/usr/share/fonts/TTF/DejaVuSans.ttf"
        };
        const char* boldPaths[] = {
            "assets/font-bold.ttf",
            "C:/Windows/Fonts/segoeuib.ttf",
            "C:/Windows/Fonts/arialbd.ttf",
            "arialbd.ttf",
            "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
            "/usr/share/fonts/TTF/DejaVuSans-Bold.ttf"
        };
        int regularCount = sizeof(regularPaths) / sizeof(regularPaths[0]);
        int boldCount = sizeof(boldPaths) / sizeof(boldPaths[0]);

        if (!tryOpen(regularFont, regularPaths, regularCount)) return false;
        if (!tryOpen(boldFont, boldPaths, boldCount)) {
            tryOpen(boldFont, regularPaths, regularCount);
        }
        ready = true;
        return true;
    }

    bool isReady() const { return ready; }
    const sf::Font& regular() const { return regularFont; }
    const sf::Font& bold() const { return boldFont; }
};

#endif
