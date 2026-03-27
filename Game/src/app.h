#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <memory>
#include "game.h"

class App {
public:
    App(int width, int height, const char* title);
    ~App();

    App(const App&) = delete;
    App& operator=(const App&) = delete;

    bool init();
    void run(std::unique_ptr<Game> game);

    void disable_cursor();
    int get_width() const { return _width; }
    int get_height() const { return _height; }
    GLFWwindow* get_native_window() const { return _window; }

private:
    static void mouse_callback_static(GLFWwindow* window, double xpos, double ypos);
    static void resize_callback_static(GLFWwindow* window, int width, int height);

    GLFWwindow* _window = nullptr;
    int _width;
    int _height;
    const char* _title;
    
    std::unique_ptr<Game> _game;
};
