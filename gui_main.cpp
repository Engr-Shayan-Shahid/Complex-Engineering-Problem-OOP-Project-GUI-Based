#include "gui/GuiApp.h"

int main() {
    GuiApp app;
    if (!app.start()) {
        return 1;
    }
    app.run();
    return 0;
}
