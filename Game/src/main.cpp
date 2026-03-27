#include "app.h"
#include "game.h"

int main() {
    App app(1280, 720, "My Game Engine");
    
    if (app.init()) {
        app.run(std::make_unique<Game>());
    }

    return 0;
}
