#include <iostream>

#include "game.h"
#include "app.h"
#include "resource_manager.h"

Game::Game()
	: _camera(glm::vec3(0.0f, 2.5, 10.0f), glm::vec3(0.0f, 0.0f, -1.0f)) {
}

Game::~Game() {
    ResourceManager::clear();
}

bool Game::init(App& app) {
	int width = app.get_width();
	int height = app.get_height();
	_lastX = (float)width / 2.0f;
	_lastY = (float)height / 2.0f;

	app.disable_cursor();

	// 1. Resources
	ResourceManager::load_shader("main", "shaders/vertex.glsl", "shaders/fragment.glsl");
	ResourceManager::load_shader("unlit", "shaders/unlit_vertex.glsl", "shaders/unlit_fragment.glsl");
    ResourceManager::load_texture("container", "resources/images/container.jpg");
    ResourceManager::load_texture("wall", "resources/images/wall.jpg");
    ResourceManager::load_texture("grass", "resources/images/grass.jpg", glm::vec2(8.0f));
	ResourceManager::load_model("cube", "resources/models/cube.mdl");

    // 2. Scene Data (The Light)
    _mainLight = std::make_unique<PointLight>(
        glm::vec3(1.2f, 1.0f, 2.0f), // Position
        glm::vec3(1.0f, 1.0f, 1.0f), // Color
        0.2f, // Ambient intensity
        0.5f, // Diffuse intensity
        1.0f  // Specular intensity (multiplier for material specular)
    );

	// 3. Materials
	_woodMaterial = std::make_unique<Material>(
        ResourceManager::get_shader("main"), ResourceManager::get_texture("container"), 
        glm::vec3(1.0f), 1.0f, 1.0f, 0.5f, 32.0f
    );

	_wallMaterial = std::make_unique<Material>(
        ResourceManager::get_shader("main"), ResourceManager::get_texture("wall"), 
        glm::vec3(0.8f, 0.8f, 1.0f), 1.0f, 1.0f, 0.3f, 16.0f
    );

	_grassMaterial = std::make_unique<Material>(
        ResourceManager::get_shader("main"), ResourceManager::get_texture("grass"), 
        glm::vec3(1.0f), 1.0f, 1.0f, 0.1f, 8.0f
    );

	_lightMaterial = std::make_unique<Material>(
        ResourceManager::get_shader("unlit"), nullptr, 
        _mainLight->color
    );

	// 4. Objects
    Model* cube = ResourceManager::get_model("cube");
	_objects.emplace_back(*cube, *_woodMaterial, glm::vec3(0.0f, 0.0f, 0.0f));
	_objects.emplace_back(*cube, *_wallMaterial, glm::vec3(2.0f, 0.0f, -2.0f));
	_objects.emplace_back(*cube, *_grassMaterial, glm::vec3(0.0f, -0.7f, 0.0f), glm::vec3(40.0, 0.01, 40.0));

	_lightBox = std::make_unique<Object>(*cube, *_lightMaterial, _mainLight->position, glm::vec3(0.2f));

	// 5. Global Setup
	glm::mat4 projection = _camera.get_projection((float)width, (float)height);
	ResourceManager::get_shader("main")->set_uniform_4m("projection", projection);
	ResourceManager::get_shader("unlit")->set_uniform_4m("projection", projection);

	return true;
}

void Game::process_inputs(GLFWwindow* window, float dt) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS)
		_camera.move(CAM_UP, dt);
	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS)
		_camera.move(CAM_DOWN, dt);
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		_camera.move(CAM_FORWARD, dt);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		_camera.move(CAM_BACKWARD, dt);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		_camera.move(CAM_LEFT, dt);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		_camera.move(CAM_RIGHT, dt);
}

void Game::update(float dt) {
    static float angle = 0.0f;
    angle += 20.0f * dt;
    if (!_objects.empty()) {
        _objects[0].set_rotation(glm::vec3(0.0f, angle, angle * 0.5f));
    }
}

void Game::render() {
	glClearColor(125.0f / 255.0f, 207.0f / 255.0f, 231.0f / 255.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 view = _camera.get_view();
    Shader* mainShader = ResourceManager::get_shader("main");

	mainShader->activate();
    
    // Set Global Light Properties
	mainShader->set_uniform_3f("uLightPos", _mainLight->position.x, _mainLight->position.y, _mainLight->position.z);
	mainShader->set_uniform_3f("uLightColor", _mainLight->color.r, _mainLight->color.g, _mainLight->color.b);
    mainShader->set_uniform_1f("uAmbientIntensity", _mainLight->ambient);
    mainShader->set_uniform_1f("uDiffuseIntensity", _mainLight->diffuse);
    mainShader->set_uniform_1f("uSpecularIntensity", _mainLight->specular);

	glm::vec3 camPos = _camera.get_position();
	mainShader->set_uniform_3f("uViewPos", camPos.x, camPos.y, camPos.z);
	mainShader->set_uniform_4m("view", view);

	for (const auto& obj : _objects) {
		obj.draw();
	}

    Shader* unlitShader = ResourceManager::get_shader("unlit");
	unlitShader->activate();
	unlitShader->set_uniform_4m("view", view);
	_lightBox->draw();
}

void Game::on_mouse_move(double xpos, double ypos) {
	float x = static_cast<float>(xpos);
	float y = static_cast<float>(ypos);

	if (_firstMouseMove) {
		_lastX = x;
		_lastY = y;
		_firstMouseMove = false;
	}

	float xOffset = x - _lastX;
	float yOffset = _lastY - y;

	_lastX = x;
	_lastY = y;

	_camera.look_at(xOffset * _sensitivity, yOffset * _sensitivity);
}

void Game::on_resize(int width, int height) {
	glm::mat4 projection = _camera.get_projection((float)width, (float)height);
	ResourceManager::get_shader("main")->set_uniform_4m("projection", projection);
	ResourceManager::get_shader("unlit")->set_uniform_4m("projection", projection);
}
