#pragma once
#include <glm/glm.hpp>

struct PointLight {
	glm::vec3 position;
	glm::vec3 color;

	// Global multipliers for this specific light source
	float ambient;
	float diffuse;
	float specular;

	PointLight(glm::vec3 pos = glm::vec3(0.0f),
		glm::vec3 col = glm::vec3(1.0f),
		float amb = 0.2f,
		float diff = 0.5f,
		float spec = 1.0f)
		: position(pos), color(col), ambient(amb), diffuse(diff), specular(spec) {
	}
};
