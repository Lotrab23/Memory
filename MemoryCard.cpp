//
// Created by Korisnik on 12/13/2026.
//

#include "MemoryCard.h"

#include <string>

#include "imgui_internal.h"
#include "glm/fwd.hpp"
#include "glm/ext/matrix_transform.hpp"

void MemoryCard::SetColor() {
    color = GetColorFromInt(cardId);
}

glm::vec4 MemoryCard::GetColor() {
    if (hidden) {
        return hiddenColor;
    }
    else {
        return color;
    }
}

void MemoryCard::DisplayNumber(glm::mat4 mvp) {
    if (!hidden) {
        ImFont* font = ImGui::GetFont();
        glm::vec4 clipPos = mvp * glm::vec4(75.0f, 75.0f, 0.0f, 1.0f);

        glm::vec3 textOffset = glm::vec3(clipPos) / clipPos.w;

        ImVec2 screenSize = ImGui::GetIO().DisplaySize;
        float screenX = (textOffset.x + 1.0f) * 0.5f * screenSize.x;
        float screenY = (1.0f - textOffset.y) * 0.5f * screenSize.y;

        std::string label = std::to_string(cardId);
        ImVec2 textSize = font->CalcTextSizeA(fontSize, FLT_MAX, 0.0f, label.c_str());
        ImVec2 textPos(screenX - textSize.x * 0.5f, screenY - textSize.y * 0.5f);


        ImGui::GetBackgroundDrawList()->AddText(
            font,
            fontSize,
            textPos,
            IM_COL32(255, 255, 255, 255),
            label.c_str()
        );
    }
}


glm::vec4 MemoryCard::GetColorFromInt(int num) {
    float hue = std::fmod(num * 137.508f, 360.0f);

    float saturation = (num % 2 == 0) ? 0.85f : 0.65f;
    float value      = (num % 3 == 0) ? 0.75f : 0.95f;

    float c = value * saturation;
    float x = c * (1.0f - std::fabs(std::fmod(hue / 60.0f, 2.0f) - 1.0f));
    float m = value - c;

    float r = 0.0f, g = 0.0f, b = 0.0f;
    if      (hue < 60.0f)  { r = c; g = x; b = 0.0f; }
    else if (hue < 120.0f) { r = x; g = c; b = 0.0f; }
    else if (hue < 180.0f) { r = 0.0f; g = c; b = x; }
    else if (hue < 240.0f) { r = 0.0f; g = x; b = c; }
    else if (hue < 300.0f) { r = x; g = 0.0f; b = c; }
    else                   { r = c; g = 0.0f; b = x; }

    return glm::vec4(r + m, g + m, b + m, 1.0f);

}
