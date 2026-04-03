#include "object.h"

Object::Object(Model& mesh, Material& material, glm::vec3 position, glm::vec3 scale)
	: _mesh(mesh), _material(material), _position(position), _scale(scale)
{
	_mesh.bind();
}

glm::mat4 Object::get_world_mat() const
{
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, this->_position);
	model = glm::scale(model, this->_scale);
	return model;
}

void Object::draw() const
{
	// 1. Apply material (shader + texture)
	this->_material.apply();

	// 2. Set the unique model matrix for this object
	this->_material.shader->set_uniform_4m("model", this->get_world_mat());

	// 3. Draw the mesh
	glBindVertexArray(this->_mesh.get_vao());
	glDrawArrays(GL_TRIANGLES, 0, 36);
}
