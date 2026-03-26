#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "texture.h"
#include "model.h"
#include "camera.h"

#define WIDTH 1280
#define HEIGHT 720 

// timing
float deltaTime = 0.0f;	// time between current frame and last frame
float lastFrame = 0.0f;

Camera camera(glm::vec3(0.0f, 0.0f, 5.0f), glm::vec3(0.0f, 0.0f, -1.0f));

// start mouse at center.
float lastX = WIDTH / 2.0f;
float lastY = HEIGHT / 2.0f;
bool firstMouseMove = true;
float sensitivity = 0.05f;

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    float x = static_cast<float>(xpos);
    float y = static_cast<float>(ypos);

    if (firstMouseMove) 
    {
        lastX = x;
        lastY = y;
        firstMouseMove = false;
    }

    float xOffset = x - lastX;
    // reversed since y-coordinates go from bottom to top
    float yOffset = lastY - y;

    lastX = x;
    lastY = y;

    camera.look_at(xOffset * sensitivity, yOffset * sensitivity);
}

void process_inputs(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    {
        glfwSetWindowShouldClose(window, 1);
    }

    // Camera movement
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.move(CAM_FORWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.move(CAM_BACKWARD, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.move(CAM_LEFT, deltaTime);

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.move(CAM_RIGHT, deltaTime);
}

void resize_callback(GLFWwindow* window, int width, int height)
{
    // make sure the viewport matches the new window dimensions; note that width and
    // height will be significantly larger than specified on retina displays.
    glViewport(0, 0, width, height);
}

int main() {
    if (!glfwInit()) {
        std::cout << "Failed to init GLFW\n";
        return -1;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Game", NULL, NULL);
    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, resize_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    // disable mouse cursor.
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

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

    glm::mat4 projection = camera.get_projection(WIDTH, HEIGHT);
    shader.set_uniform_4m("projection", projection);

    while (!glfwWindowShouldClose(window)) {
        // per-frame time logic
        // --------------------
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        process_inputs(window);

        glClearColor(0.8f, 0.2f, 0.4f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glm::mat4 view = camera.get_view();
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
