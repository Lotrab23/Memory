#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>
#include <fstream>
#include <random>
#include <ctime>

#include <map>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "MemoryCard.h"
#include "InitClass.h"
#include "GameManager.h"

GameManager gameManager;
glm::vec2 mouseToOrthoBottomLeft(double mouseX, double mouseY, float screenW, float screenH, float orthoW, float orthoH) {
    float x = (static_cast<float>(mouseX) / screenW) * orthoW;
    float y = (1.0f - (static_cast<float>(mouseY) / screenH)) * orthoH; // Flip Y
    return glm::vec2(x, y);
}
void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    double xpos, ypos;
    int windowWidth, windowHeight;
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        glfwGetCursorPos(window, &xpos, &ypos);
        glfwGetWindowSize(window, &windowWidth, &windowHeight);
        glm::vec2 pos = mouseToOrthoBottomLeft(xpos, ypos, windowWidth, windowHeight, 1920, 1080);
        if ((pos.x >= 150 && pos.x <= 140 + 160 * gameManager.s_CardsInRow && static_cast<int>(pos.x - 150) % 160 <= 150) && (pos.y >= 150 && pos.y <= 140 + 160 * gameManager.s_CardsInColumn && static_cast<int>(pos.y - 150) % 160 <= 150)) {
            gameManager.SquareClicked(static_cast<int>(pos.x - 150) / 160, static_cast<int>(pos.y - 150) / 160);
        }
    }
}

int main() {

    GLFWwindow* window;
    if (!glfwInit())
        return -1;
    window = glfwCreateWindow(1920, 1080, "Test", NULL, NULL);
    int windowWidth;
    int windowHeight;
    glfwGetWindowSize(window, &windowWidth, &windowHeight);
    if (!window)
    {
        glfwTerminate();
        return -1;
    }

    glfwSetInputMode(window, GLFW_STICKY_MOUSE_BUTTONS, GLFW_CURSOR_NORMAL);
    glfwSetMouseButtonCallback(window, MouseButtonCallback);


    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    float position[16] = {
         0.f,  -0.f,   0.f, 0.f,
         150.f, 0.f,   1.f, 0.f,
         150.f, 150.f, 1.f, 1.f,
         0.f,   150.f, 0.f, 1.f
    };
    GLuint vao;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    GLuint vertex_buffer;
    glGenBuffers(1, &vertex_buffer);
    glBindBuffer(GL_ARRAY_BUFFER, vertex_buffer);
    glBufferData(GL_ARRAY_BUFFER, sizeof(position), position, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    unsigned int indices[6] = {
        0, 1, 2,
        2, 3, 0
    };
    GLuint ebo;
    glGenBuffers(1, &ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    ShaderProgramSource fileSource = ParseShader("Res/Shaders/basic.shader");
    GLuint shader = CreateShader(fileSource.VertexSource, fileSource.FragmentSource);
    glUseProgram(shader);

    float sizeMulti = 1.f;
    glm::mat4 proj = glm::ortho(0.0f, windowWidth / sizeMulti, 0.0f , windowHeight/sizeMulti);

    glm::mat4 model = glm::translate(glm::mat4 (1.0f), glm::vec3(100/ sizeMulti + 50, 100/sizeMulti, 0));
    glm::mat4 mvp = proj * model;

    gameManager.Setup();
    while (!glfwWindowShouldClose(window))
    {
        glUseProgram(shader);
        glBindVertexArray(vao);
        glfwGetWindowSize(window, &windowWidth, &windowHeight);
        proj = glm::ortho(0.0f, windowWidth / sizeMulti, 0.0f , windowHeight/sizeMulti);

        glViewport(0, 0, windowWidth, windowHeight);
        for (int i = 0; i < gameManager.s_CardsInRow; i++) {
            for (int j = 0; j < gameManager.s_CardsInColumn; j++) {
                model = glm::translate(glm::mat4 (1.0f), gameManager.Cards[i][j]->position);
                mvp = proj * model;
                GLCall(glUniformMatrix4fv(glGetUniformLocation(shader, "u_MVP"), 1, GL_FALSE, &mvp[0][0]));
                GLCall(glUniform4f(glGetUniformLocation(shader, "u_Color"), gameManager.Cards[i][j]->GetColor()[0], gameManager.Cards[i][j]->GetColor()[1], gameManager.Cards[i][j]->GetColor()[2], gameManager.Cards[i][j]->GetColor()[3]));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
            }
        }
        glfwSwapBuffers(window);
        glfwPollEvents();

    }
    glfwTerminate();
    return 0;
}