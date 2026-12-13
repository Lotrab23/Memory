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
void MouseButtonCallback(GLFWwindow* window, int button, int action, int mods) {
    double xpos, ypos;
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        glfwGetCursorPos(window, &xpos, &ypos);
        std::cout << xpos << " " << 1080- ypos << std::endl;
    }

}
int main() {
    GLFWwindow* window;
    if (!glfwInit())
        return -1;
    window = glfwCreateWindow(1920, 1080, "Test", NULL, NULL);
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
    time_t timestamp;
    time(&timestamp);
    std::default_random_engine generator;
    generator.seed(timestamp);
    std::uniform_int_distribution<int> distribution(1,6);

    std::map<int, int> generated;
    for (int i = 1; i <= 6; i++) {
        generated[i] = 0;
    }
    int Cards[4][3];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            while (true)
            {
                int roll = distribution(generator);
                std::cout << roll << std::endl;
                if (generated.find(roll)->second == 2) {
                }
                else {
                    Cards[i][j] = roll;
                    generated.find(roll)->second++;
                    break;
                }
            }
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            std::cout << Cards[i][j] << " ";
        }
        std::cout << std::endl;
    }
    MemoryCard memoryCards[4][3];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            memoryCards[i][j].position = glm::vec3(150 * (i+1) + (10*(i)), (150 * (j+1)) + (10*(j)), 0);
            memoryCards[i][j].cardId = Cards[i][j];
            memoryCards[i][j].SetColor();
        }
    }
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
    glm::mat4 proj = glm::ortho(0.0f, 1920.0f / sizeMulti, 0.0f , 1080.f/sizeMulti);

    glm::mat4 model = glm::translate(glm::mat4 (1.0f), glm::vec3(100/ sizeMulti + 50, 100/sizeMulti, 0));
    glm::mat4 mvp = proj * model;
    //GLCall(glUniform4f(0, , v1, v2, v3));

    while (!glfwWindowShouldClose(window))
    {
        glUseProgram(shader);
        glBindVertexArray(vao);

        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 3; j++) {
                model = glm::translate(glm::mat4 (1.0f), memoryCards[i][j].position);
                mvp = proj * model;
                GLCall(glUniformMatrix4fv(glGetUniformLocation(shader, "u_MVP"), 1, GL_FALSE, &mvp[0][0]));
                GLCall(glUniform4f(glGetUniformLocation(shader, "u_Color"), memoryCards[i][j].GetColor()[0], memoryCards[i][j].GetColor()[1], memoryCards[i][j].GetColor()[2], memoryCards[i][j].GetColor()[3]));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
            }
        }
        glfwSwapBuffers(window);
        glfwPollEvents();

    }
    glfwTerminate();
    return 0;
}