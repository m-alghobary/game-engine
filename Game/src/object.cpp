#include "object.h"

Object::Object(Model& mesh, Texture* texture, glm::vec3 position)
	: _mesh(mesh), _texture(texture), _position(position)
{
	_mesh.bind();
}

glm::mat4 Object::get_world_mat() const
{
	glm::mat4 model = glm::mat4(1.0f);
	return glm::translate(model, this->_position);
}

void Object::activate() const
{
	glBindVertexArray(this->_mesh.get_vao());
}

void Object::draw() const
{
	glBindVertexArray(this->_mesh.get_vao());
	glDrawArrays(GL_TRIANGLES, 0, 36);
}
