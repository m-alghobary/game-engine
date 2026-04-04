#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

enum CamMovementDir
{
	CAM_FORWARD,
	CAM_BACKWARD,
	CAM_LEFT,
	CAM_RIGHT,
	CAM_UP,
	CAM_DOWN
};

class Camera
{
public:
	Camera(glm::vec3 pos, glm::vec3 forward, glm::vec3 worldUp = glm::vec3(0.0f, 1.0f, 0.0f));

	glm::mat4 get_view() const;
	glm::mat4 get_projection(float width, float height) const;
	glm::vec3 get_position() const { return _position; }
	void move(CamMovementDir dir, float step);
	void look_at(float xOffset, float yOffset);
private:
	const float SPEED = 2.0f;

	glm::vec3 _position;
	glm::vec3 _forward;
	glm::vec3 _right;
	glm::vec3 _up;
	glm::vec3 _worldUp;

	float _yaw = -90.0f;
	float _pitch = 0.0f;
	float _near = 0.1f;
	float _far = 100.0;
	float _fovy = 45.0;
};