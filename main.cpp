#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <iostream>
#include <sstream>
#include <fstream>

#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"

#include "imgui/imgui.h"
#include "imgui/imgui_impl_glfw.h"
#include "imgui/imgui_impl_opengl3.h"
#include "imgui/imgui_internal.h"

#include "MemoryCard.h"
#include "InitClass.h"
#include "GameManager.h"

int leftMargin   = 400;
int rightMargin  = 150;
int topMargin    = 150;
int bottomMargin = 150;

GameManager gameManager;
static glm::vec3 scrollOffset(0.0f, 0.0f, 0.0f);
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
        glm::vec2 pos = mouseToOrthoBottomLeft(xpos, ypos, windowWidth, windowHeight, windowWidth, windowHeight);

        float adjustedX = pos.x + scrollOffset.x;
        float adjustedY = pos.y + scrollOffset.y;


        bool insideMargins = (pos.x >= leftMargin && pos.x <= windowWidth - rightMargin) &&
                             (pos.y >= bottomMargin && pos.y <= windowHeight - topMargin);


        if (insideMargins &&
            (adjustedX >= 400 && adjustedX <= 390 + 160 * gameManager.s_CardsInRow && static_cast<int>(adjustedX - 400) % 160 <= 150) &&
            (adjustedY >= 150 && adjustedY <= 140 + 160 * gameManager.s_CardsInColumn && static_cast<int>(adjustedY - 150) % 160 <= 150)) {

            int row = static_cast<int>(adjustedX - 400) / 160;
            int col = static_cast<int>(adjustedY - 150) / 160;
            gameManager.SquareClicked(row, col);
            }

        if ((pos.x >= 400 && pos.x <= 390 + 160 * gameManager.s_CardsInRow && static_cast<int>(pos.x - 400) % 160 <= 150) && (pos.y >= 150 && pos.y <= 140 + 160 * gameManager.s_CardsInColumn && static_cast<int>(pos.y - 150) % 160 <= 150)) {

        }

    }
}
void DrawOutlinedText(ImDrawList* drawList, ImFont* font, float fontSize, ImVec2 pos, ImU32 textColor, ImU32 outlineColor, const char* text, float thickness = 1.5f) {
    drawList->AddText(font, fontSize, ImVec2(pos.x - thickness, pos.y - thickness), outlineColor, text);
    drawList->AddText(font, fontSize, ImVec2(pos.x + thickness, pos.y - thickness), outlineColor, text);
    drawList->AddText(font, fontSize, ImVec2(pos.x - thickness, pos.y + thickness), outlineColor, text);
    drawList->AddText(font, fontSize, ImVec2(pos.x + thickness, pos.y + thickness), outlineColor, text);

    drawList->AddText(font, fontSize, pos, textColor, text);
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


    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    ImGui_ImplOpenGL3_Init();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui::StyleColorsDark();




    int scissorX = leftMargin;
    int scissorY = bottomMargin;
    int scissorW = windowWidth - leftMargin - rightMargin;
    int scissorH = windowHeight - topMargin - bottomMargin;



    glEnable(GL_SCISSOR_TEST);
    glScissor(scissorX, scissorY, scissorW, scissorH);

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

    gameManager.NewGame(4,4);

    int NewGameRows = 4, NewGameCollumns = 4;
    float winFontSize = 100.0f;
    while (!glfwWindowShouldClose(window))
    {
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader);
        glBindVertexArray(vao);
        glfwGetWindowSize(window, &windowWidth, &windowHeight);
        proj = glm::ortho(0.0f, windowWidth / sizeMulti, 0.0f , windowHeight/sizeMulti);

        glViewport(0, 0, windowWidth, windowHeight);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImDrawList* bgList = ImGui::GetBackgroundDrawList();
        bgList->PushClipRect(
            ImVec2((float)leftMargin, (float)topMargin),
            ImVec2((float)(windowWidth - rightMargin), (float)(windowHeight - bottomMargin)),
            true
        );
        int scissorW = windowWidth - leftMargin - rightMargin;
        int scissorH = windowHeight - topMargin - bottomMargin;
        glEnable(GL_SCISSOR_TEST);
        glScissor(scissorX, scissorY, scissorW, scissorH);
        for (int i = 0; i < gameManager.s_CardsInRow; i++) {
            for (int j = 0; j < gameManager.s_CardsInColumn; j++) {
                model = glm::translate(glm::mat4 (1.0f), gameManager.Cards[i][j]->position - scrollOffset);
                mvp = proj * model;
                GLCall(glUniformMatrix4fv(glGetUniformLocation(shader, "u_MVP"), 1, GL_FALSE, &mvp[0][0]));
                GLCall(glUniform4f(glGetUniformLocation(shader, "u_Color"), gameManager.Cards[i][j]->GetColor()[0], gameManager.Cards[i][j]->GetColor()[1], gameManager.Cards[i][j]->GetColor()[2], gameManager.Cards[i][j]->GetColor()[3]));
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);

                gameManager.Cards[i][j]->DisplayNumber(mvp);

            }
        }
        glDisable(GL_SCISSOR_TEST);
        bgList->PopClipRect();


        ImGuiViewport* viewport = ImGui::GetMainViewport();
        ImVec2 NewGameButtonPos = ImVec2(viewport->WorkPos.x + 20.0f,
                             viewport->WorkPos.y + 50.0f);
        ImGui::SetNextWindowPos(NewGameButtonPos, ImGuiCond_Always, ImVec2(0.f, 0.f));
        ImGui::Begin("New Game", nullptr, ImGuiWindowFlags_AlwaysAutoResize |ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | !ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
        if (ImGui::Button("New Game", ImVec2(100.f, 100.f))) {
            if (NewGameCollumns != 0 && NewGameRows != 0) {
                gameManager.NewGame(NewGameRows, NewGameCollumns);
            }

        }
        ImGui::End();


        ImVec2 SizeSlidersPos = ImVec2(viewport->WorkPos.x + 20.0f,
                             viewport->WorkPos.y + 160.0f);
        ImGui::SetNextWindowPos(SizeSlidersPos, ImGuiCond_Always, ImVec2(0.f, 0.f));
        ImGui::Begin("Sliders", nullptr, ImGuiWindowFlags_AlwaysAutoResize |ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | !ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
        ImGui::SliderInt("Rows", &NewGameRows, 1, 50);
        ImGui::SliderInt("Collumns", &NewGameCollumns, 1, 50);
        if ((NewGameRows * NewGameCollumns) % 2 != 0) {
            NewGameCollumns+=1;
        }
        float a;
        ImGui::End();

        float gridWidth  = 160.0f * gameManager.s_CardsInRow - 10.0f;
        float gridHeight = 160.0f * gameManager.s_CardsInColumn - 10.0f;

        float maxScrollX = std::max(0.0f, gridWidth - (float)scissorW);
        float maxScrollY = std::max(0.0f, gridHeight - (float)scissorH);

        scrollOffset.x = glm::clamp(scrollOffset.x, 0.0f,maxScrollX);
        scrollOffset.y = glm::clamp(scrollOffset.y, 0.0f,maxScrollY);
        ImVec2 XCordSliderPos = ImVec2(viewport->WorkPos.x + 400.f, viewport->WorkPos.y + viewport->WorkSize.y - 100.f);
        ImVec2 XCordSliderSize = ImVec2(std::min(gridWidth, (float)(windowWidth - rightMargin - leftMargin)), 20.f);
        ImGui::SetNextWindowPos(XCordSliderPos, ImGuiCond_Always, ImVec2(0.f, 0.f));
        ImGui::Begin("CardOffsetXCordSlider", 0, ImGuiWindowFlags_AlwaysAutoResize |ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | !ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
        ImGui::SetNextItemWidth(XCordSliderSize.x);
        ImGui::SliderFloat("##Horizontal", &scrollOffset.x, 0.0f, maxScrollX, "", ImGuiSliderFlags_NoInput);
        ImGui::End();

        ImVec2 YCordSliderSize = ImVec2(20.f, std::min(gridHeight, (float)(windowHeight - bottomMargin - topMargin)));
        ImVec2 YCordSliderPos = ImVec2(viewport->WorkPos.x + 350 , viewport->WorkPos.y + viewport->WorkSize.y - YCordSliderSize.y - 150.f);
        ImGui::SetNextWindowPos(YCordSliderPos, ImGuiCond_Always, ImVec2(0.f, 0.f));
        ImGui::Begin("CardOffsetYCordSlider", 0, ImGuiWindowFlags_AlwaysAutoResize |ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoMove | !ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
        ImGui::VSliderFloat("##Vertical", YCordSliderSize, &scrollOffset.y, 0.0f, maxScrollY, "", ImGuiSliderFlags_NoInput);
        ImGui::End();


        if (gameManager.GetCompleted()) {


            glm::vec4 gridCenterWorld(
                400.0f + gridWidth * 0.5f,
                150.0f + gridHeight * 0.5f,
                0.0f,
                1.0f
            );

            glm::vec4 clipPos = proj * gridCenterWorld;
            glm::vec3 ndc = glm::vec3(clipPos) / clipPos.w;
            ImVec2 screenSize = ImGui::GetIO().DisplaySize;
            float screenX = (ndc.x + 1.0f) * 0.5f * screenSize.x;
            screenX = viewport->WorkPos.x + viewport->WorkSize.x * 0.5f;
            float screenY = (1.0f - ndc.y) * 0.5f * screenSize.y;
            screenY = viewport->WorkPos.y + viewport->WorkSize.y * 0.5f;
            const char* message = "YOU WIN!";
            ImFont* font = ImGui::GetFont();
            ImVec2 textSize = font->CalcTextSizeA(winFontSize, FLT_MAX, 0.0f, message);
            ImVec2 textPos(screenX - textSize.x * 0.5f, screenY - textSize.y * 0.5f);
            DrawOutlinedText(
                ImGui::GetForegroundDrawList(),
                font,
                winFontSize,
                textPos,
                IM_COL32(255, 215, 0, 255),
                IM_COL32(0, 0, 0, 255),
                message,
                3.0f
            );
        }

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}