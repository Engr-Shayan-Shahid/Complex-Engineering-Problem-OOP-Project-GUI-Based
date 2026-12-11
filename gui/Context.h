#ifndef GUI_CONTEXT_H
#define GUI_CONTEXT_H

#include "AppModel.h"
#include "Theme.h"
#include "FontBank.h"
#include "ToastCenter.h"
#include "Modal.h"
#include "DeviceArt.h"

struct Context {
    AppModel& model;
    Theme& theme;
    FontBank& fonts;
    ToastCenter& toasts;
    Modal& modal;
    DeviceArt& art;
    sf::Vector2f canvas;

    const Palette& pal() const { return theme.p(); }
};

#endif
