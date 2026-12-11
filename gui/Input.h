#ifndef GUI_INPUT_H
#define GUI_INPUT_H

#include <SFML/Graphics.hpp>

struct Input {
    sf::Vector2f mouse;
    bool leftPressed = false;
    bool leftReleased = false;
    float wheel = 0.0f;
    char32_t typed = 0;
    bool keyEnter = false;
    bool keyEscape = false;
    bool keyTab = false;
    bool keyBackspace = false;
    bool keyShift = false;
};

struct Pointer {
    sf::Vector2f pos;
    bool down = false;
};

#endif
