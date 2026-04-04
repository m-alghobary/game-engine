#include "app.h"
#include <iostream>
#include <string>

App::App(int width, int height, const char* title)
    : _width(width), _height(height), _title(title) {
}

App::~App() {
    glfwTerminate();
}

bool App::init() {
    if (!glfwInit()) {
        std::cerr << "Failed to init GLFW\n";
        return false;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    _window = glfwCreateWindow(_width, _height, _title, NULL, NULL);
    if (!_window) {
        glfwTerminate();
        return false;
    }

    glfwMakeContextCurrent(_window);
    glfwSetWindowUserPointer(_window, this);

    glfwSetFramebufferSizeCallback(_window, resize_callback_static);
    glfwSetCursorPosCallback(_window, mouse_callback_static);

    if (!gladLoadGL()) {
        std::cerr << "Failed to init GLAD\n";
        return false;
    }

    glEnable(GL_DEPTH_TEST);
    return true;
}

void App::run(std::unique_ptr<Game> game) {
    _game = std::move(game);
    if (!_game || !_game->init(*this)) return;
    
    float lastFrame = 0.0f;
    float timer = 0.0f;
    int frameCount = 0;

    while (!glfwWindowShouldClose(_window)) {
        double frameStartTime = glfwGetTime();

        float currentFrame = static_cast<float>(frameStartTime);
        float deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // FPS counter logic
        timer += deltaTime;
        frameCount++;
        if (timer >= 1.0f) {
            this->_fps = frameCount; // Store FPS in the instance
            std::string newTitle = std::string(_title) + " - FPS: " + std::to_string(_fps);
            glfwSetWindowTitle(_window, newTitle.c_str());
            frameCount = 0;
            timer -= 1.0f;
        }

        _game->process_inputs(_window, deltaTime);
        _game->update(deltaTime);
        _game->render();

        glfwSwapBuffers(_window);
        glfwPollEvents();

        // Target FPS Enforcer (Limiter)
        if (_targetFps > 0) {
            double targetFrameTime = 1.0 / _targetFps;
            double frameEndTime = glfwGetTime();
            double timeElapsed = frameEndTime - frameStartTime;
            
            // If the frame was too fast, wait until we hit targetFrameTime
            while (glfwGetTime() < frameStartTime + targetFrameTime) {
                // We could use sleep here to save CPU, but busy-waiting is more precise for high FPS
            }
        }
    }
}

void App::disable_cursor()
{
    glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
}

void App::mouse_callback_static(GLFWwindow* window, double xpos, double ypos) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (app && app->_game) {
        app->_game->on_mouse_move(xpos, ypos);
    }
}

void App::resize_callback_static(GLFWwindow* window, int width, int height) {
    App* app = static_cast<App*>(glfwGetWindowUserPointer(window));
    if (app) {
        app->_width = width;
        app->_height = height;
        glViewport(0, 0, width, height);
        if (app->_game) {
            app->_game->on_resize(width, height);
        }
    }
}
