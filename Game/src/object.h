#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "model.h"
#include "texture.h"

class Object
{
public:
	Object(
		Model& mesh, 
		Texture* texture = nullptr,
		glm::vec3 position = glm::vec3(0.0f)
	);

	glm::mat4 get_world_mat() const;
	void activate() const;
	void draw() const;

private:
	Model& _mesh;
	Texture* _texture;
	glm::vec3 _position;
};
