#include <sstream>
#include <charconv>
#include <iostream>
#include <string_view>
#include "model.h"
#include "file.h"

void trim(std::string& s) {
	const char* ws = " \t\n\r\f\v"; // Standard whitespace characters
	s.erase(s.find_last_not_of(ws) + 1);         // Trim right
	s.erase(0, s.find_first_not_of(ws));         // Trim left
}

Model::Model(const char* filePath)
{
	std::optional<std::string> result = File(filePath).read();
	if (!result.has_value()) {
		return;
	}

	std::istringstream stream(*result);
	std::string line;

	bool readingVerteces = true;
	while (std::getline(stream, line)) {
		if (line.starts_with(":")) {
			if (line.starts_with(":tex-coord")) {
				readingVerteces = false;
			}

			// always skip marking lines.
			continue;
		}

		std::istringstream lineStream(line);
		std::string item;
		while (std::getline(lineStream, item, ',')) {
			trim(item);
			if (item.empty()) continue;

			float value = parse_value(item);
			if (readingVerteces) this->vertices.push_back(value);
			else this->textCoords.push_back(value);
		}
	}
}

Model::~Model()
{
	if (this->_va != 0) glDeleteVertexArrays(1, &this->_va);
	if (this->_pos_vbo != 0) glDeleteBuffers(1, &this->_pos_vbo);
	if (this->_tex_coord_tbo != 0) glDeleteBuffers(1, &this->_tex_coord_tbo);
}

void Model::bind()
{
	if (this->_va != 0) return;

	glGenVertexArrays(1, &this->_va);
	glBindVertexArray(this->_va);

	// position
	glGenBuffers(1, &this->_pos_vbo);
	glBindBuffer(GL_ARRAY_BUFFER, this->_pos_vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->vertices.size(), this->vertices.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// texture coord
	glGenBuffers(1, &this->_tex_coord_tbo);
	glBindBuffer(GL_ARRAY_BUFFER, this->_tex_coord_tbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->textCoords.size(), this->textCoords.data(), GL_STATIC_DRAW);

	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(1);

	// unbind.
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}

float Model::parse_value(std::string item)
{
	std::string_view str(item);

	float value;
	std::from_chars(str.data(), str.data() + str.size(), value);
	return value;
}
