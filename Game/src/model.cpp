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
	glDeleteVertexArrays(1, &this->va);
}

void Model::bind()
{
	glGenVertexArrays(1, &this->va);
	glBindVertexArray(this->va);

	// position
	uint32_t vb;
	glGenBuffers(1, &vb);
	glBindBuffer(GL_ARRAY_BUFFER, vb);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->vertices.size(), &this->vertices[0], GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0); // unbind.

	// texture coord
	uint32_t tb;
	glGenBuffers(1, &tb);
	glBindBuffer(GL_ARRAY_BUFFER, tb);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * this->textCoords.size(), &this->textCoords[0], GL_STATIC_DRAW);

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
