#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <memory>
#include <vector>

#include "camera.h"
#include "shader.h"
#include "texture.h"
#include "model.h"
#include "object.h"
#include "material.h"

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

    std::unique_ptr<Shader> _shader;
    std::unique_ptr<Shader> _unlitShader;

    std::unique_ptr<Texture> _woodTexture;
    std::unique_ptr<Texture> _wallTexture;
    std::unique_ptr<Texture> _grassTexture;
    
    std::unique_ptr<Model> _cubeModel;

    std::unique_ptr<Material> _woodMaterial;
    std::unique_ptr<Material> _wallMaterial;
    std::unique_ptr<Material> _lightMaterial;
    std::unique_ptr<Material> _grassMaterial;

    glm::vec3 _lightPos = glm::vec3(5.0f, 3.0f, 3.0f);
    std::unique_ptr<Object> _lightBox;

    std::vector<Object> _objects;
};
