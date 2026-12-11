#ifndef GUI_LAYOUT_H
#define GUI_LAYOUT_H

struct Layout {
    static constexpr float CANVAS_W = 2560.0f;
    static constexpr float CANVAS_H = 1440.0f;
    static constexpr float SIDEBAR_W = 380.0f;
    static constexpr float MARGIN = 48.0f;
    static constexpr float LEFT = SIDEBAR_W + MARGIN;
    static constexpr float RIGHT = CANVAS_W - MARGIN;
    static constexpr float WIDTH = RIGHT - LEFT;
    static constexpr float TOP = 196.0f;
    static constexpr float BOTTOM = CANVAS_H - 44.0f;
    static constexpr float HEIGHT = BOTTOM - TOP;
};

#endif
