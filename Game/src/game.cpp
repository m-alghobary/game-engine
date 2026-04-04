#include <iostream>

#include "game.h"
#include "app.h"

Game::Game()
	: _camera(glm::vec3(0.0f, 2.5, 10.0f), glm::vec3(0.0f, 0.0f, -1.0f)) {
}

Game::~Game() {}

bool Game::init(App& app) {
	int width = app.get_width();
	int height = app.get_height();
	_lastX = (float)width / 2.0f;
	_lastY = (float)height / 2.0f;

	app.disable_cursor();

	// Shaders
	_shader = std::make_unique<Shader>("shaders/vertex.glsl", "shaders/fragment.glsl");
	_unlitShader = std::make_unique<Shader>("shaders/unlit_vertex.glsl", "shaders/unlit_fragment.glsl");

	// Resources
	_woodTexture = std::make_unique<Texture>("resources/images/container.jpg", GL_REPEAT, GL_LINEAR);
	_wallTexture = std::make_unique<Texture>("resources/images/wall.jpg", GL_REPEAT, GL_LINEAR);
	_grassTexture = std::make_unique<Texture>("resources/images/grass.jpg", GL_REPEAT, GL_LINEAR, glm::vec2(8.0));
	_cubeModel = std::make_unique<Model>("resources/models/cube.mdl");

	// Create Materials
	_woodMaterial = std::make_unique<Material>(_shader.get(), _woodTexture.get(), glm::vec3(1.0f), 0.1f, 1.0f, 0.5f, 32.0f);
	_wallMaterial = std::make_unique<Material>(_shader.get(), _wallTexture.get(), glm::vec3(0.8f, 0.8f, 1.0f), 0.1f, 0.8f, 0.3f, 16.0f);
	_grassMaterial = std::make_unique<Material>(_shader.get(), _grassTexture.get(), glm::vec3(1.0f), 0.1f, 1.0f, 0.1f, 8.0f);
	_lightMaterial = std::make_unique<Material>(_unlitShader.get(), nullptr, glm::vec3(255.0f / 255.0f, 223.0f / 255.0f, 34.0f / 255.0f));

	// Create Objects
	_objects.emplace_back(*_cubeModel, *_woodMaterial, glm::vec3(0.0f, 0.0f, 0.0f));
	_objects.emplace_back(*_cubeModel, *_wallMaterial, glm::vec3(2.0f, 0.0f, -2.0f));
	_objects.emplace_back(*_cubeModel, *_grassMaterial, glm::vec3(0.0f, -0.7f, 0.0f), glm::vec3(40.0, 0.01, 40.0));

	// Light Box (a small white cube)
	_lightBox = std::make_unique<Object>(*_cubeModel, *_lightMaterial, _lightPos, glm::vec3(0.2f));

	// Setup Projection
	glm::mat4 projection = _camera.get_projection((float)width, (float)height);

	_shader->activate();
	_shader->set_uniform_4m("projection", projection);

	_unlitShader->activate();
	_unlitShader->set_uniform_4m("projection", projection);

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
    angle += 20.0f * dt; // Rotate 20 degrees per second

    if (!_objects.empty()) {
        _objects[0].set_rotation(glm::vec3(0.0f, angle, angle * 0.5f));
    }

    // Optionally: Make the light rotate
     _lightPos.x = sin(glfwGetTime()) * 2.0f;
     _lightPos.z = cos(glfwGetTime()) * 2.0f;
     _lightBox->set_position(_lightPos);
}

void Game::render() {
	glClearColor(125.0f / 255.0f, 207.0f / 255.0f, 231.0f / 255.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glm::mat4 view = _camera.get_view();

	// 1. Draw scene objects with lighting
	_shader->activate();
	_shader->set_uniform_3f("uLightPos", _lightPos.x, _lightPos.y, _lightPos.z);
	_shader->set_uniform_3f("uLightColor", 1.0f, 1.0f, 1.0f);

	// Pass camera position for specular highlights
	glm::vec3 camPos = _camera.get_position();
	_shader->set_uniform_3f("uViewPos", camPos.x, camPos.y, camPos.z);

	_shader->set_uniform_4m("view", view);

	for (const auto& obj : _objects) {
		obj.draw();
	}

	// 2. Draw the light source itself (Unlit)
	_unlitShader->activate();
	_unlitShader->set_uniform_4m("view", view);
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

	if (_shader) {
		_shader->activate();
		_shader->set_uniform_4m("projection", projection);
	}
	if (_unlitShader) {
		_unlitShader->activate();
		_unlitShader->set_uniform_4m("projection", projection);
	}
}
