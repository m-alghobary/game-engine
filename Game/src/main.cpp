#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "texture.h"
#include "model.h"

#define WIDTH 1280
#define HEIGHT 720 

void resize_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

void process_inputs(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, 1);
    }
}

int main() {
    if (!glfwInit()) {
        std::cout << "Failed to init GLFW\n";
        return -1;
    }

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Game", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, resize_callback);

    if (!gladLoadGL()) {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    Shader shader("shaders/vertex.glsl", "shaders/fragment.glsl");
    Texture wood("resources/images/container.jpg", GL_REPEAT, GL_LINEAR);
    Texture wall("resources/images/wall.jpg", GL_REPEAT, GL_LINEAR);

    Model cube("resources/models/cube.mdl");
    cube.bind();

    glm::mat4 projection = glm::mat4(1.0f);
    projection = glm::perspective(glm::radians(45.0f), (float)WIDTH / (float)HEIGHT, 0.1f, 100.0f);
    shader.set_uniform_4m("projection", projection);

    while (!glfwWindowShouldClose(window)) {
        process_inputs(window);

        glClearColor(0.8f, 0.2f, 0.4f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = glm::mat4(1.0f); // make sure to initialize matrix to identity matrix first
        view = glm::translate(view, glm::vec3(0.0f, 0.0f, -3.0f));
        shader.set_uniform_4m("view", view);

        glBindVertexArray(cube.va);

        wood.bind_to_shader(&shader, "boxTexture", 0);
        glm::mat4 model = glm::mat4(1.0f);
        glm::vec3 pos1 = glm::vec3(1.0f, 0.0f, 0.0f);
        model = glm::translate(model, pos1);
        shader.set_uniform_4m("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        wall.bind_to_shader(&shader, "boxTexture", 0);
        model = glm::mat4(1.0f);
        glm::vec3 pos2 = glm::vec3(-1.0f, 0.0f, 0.0f);
        model = glm::translate(model, pos2);
        shader.set_uniform_4m("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
