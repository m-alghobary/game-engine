#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "model.h"
#include "material.h"

class Object
{
public:
	Object(
		Model& mesh, 
		Material& material,
		glm::vec3 position = glm::vec3(0.0f),
		glm::vec3 scale = glm::vec3(1.0f)
	);

	glm::mat4 get_world_mat() const;
	void draw() const;

	void set_position(glm::vec3 pos) { _position = pos; }

private:
	Model& _mesh;
	Material& _material;
	glm::vec3 _position;
	glm::vec3 _scale;
};
