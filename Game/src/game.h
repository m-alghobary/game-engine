#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "camera.h"
#include "object.h"
#include "material.h"
#include "resource_manager.h"
#include "light.h"

class App;

class Game {
public:
    Game();
    ~Game();

    bool init(App& app);
    void process_inputs(GLFWwindow* window, float dt);
    void update(float dt);
    void render();

    void on_mouse_move(double xpos, double ypos);
    void on_resize(int width, int height);

private:
    Camera _camera;
    float _lastX = 0;
    float _lastY = 0;
    bool _firstMouseMove = true;
    float _sensitivity = 0.05f;

    // Materials
    std::unique_ptr<Material> _woodMaterial;
    std::unique_ptr<Material> _wallMaterial;
    std::unique_ptr<Material> _grassMaterial;
    std::unique_ptr<Material> _lightMaterial;

    // Objects
    std::vector<Object> _objects;
    std::unique_ptr<Object> _lightBox;

    // Scene Data
    std::unique_ptr<PointLight> _mainLight;
};
