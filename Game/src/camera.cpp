#include "camera.h"

Camera::Camera(glm::vec3 pos, glm::vec3 forward, glm::vec3 worldUp)
{
	this->_position = pos;
	this->_forward = forward;
	this->_worldUp = worldUp;
	this->_right = glm::cross(forward, worldUp);
	this->_up = glm::cross(this->_right, this->_forward);
}

glm::mat4 Camera::get_view() const
{
	return glm::lookAt(this->_position, this->_position + this->_forward, this->_up);
}

glm::mat4 Camera::get_projection(float width, float height) const
{
	glm::mat4 projection = glm::mat4(1.0f);
	return glm::perspective(glm::radians(this->_fovy), width / height, this->_near, this->_far);
}

void Camera::move(CamMovementDir dir, float dt)
{
	float step = SPEED * dt;
	if (dir == CAM_UP)
		this->_position += this->_up * step;
	
	if (dir == CAM_DOWN)
		this->_position -= this->_up * step;

	if (dir == CAM_FORWARD)
		this->_position += this->_forward * step;

	if (dir == CAM_BACKWARD)
		this->_position -= this->_forward * step;

	if (dir == CAM_LEFT)
		this->_position -= this->_right * step;

	if (dir == CAM_RIGHT)
		this->_position += this->_right * step;
}

void Camera::look_at(float xOffset, float yOffset)
{
	_yaw += xOffset;
	_pitch += yOffset;

	// make sure that when pitch is out of bounds, screen doesn't get flipped
	if (_pitch > 89.0f) _pitch = 89.0f;
	if (_pitch < -89.0f) _pitch = -89.0f;

	glm::vec3 newForward;
	newForward.x = cos(glm::radians(_yaw)) * cos(glm::radians(_pitch));
	newForward.y = sin(glm::radians(_pitch));
	newForward.z = sin(glm::radians(_yaw)) * cos(glm::radians(_pitch));

	this->_forward = glm::normalize(newForward);
	this->_right = glm::cross(this->_forward, this->_worldUp);
	this->_up = glm::cross(this->_right, this->_forward);
}
