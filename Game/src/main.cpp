#include "app.h"
#include "game.h"

int main() {
    App app(1280, 720, "My Game Engine");
    
    if (app.init()) {
        app.set_target_fps(60);
        app.show_fps();
        app.run(std::make_unique<Game>());
    }

    return 0;
}
