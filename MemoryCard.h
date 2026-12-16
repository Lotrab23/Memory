//
// Created by Korisnik on 12/13/2026.
//

#ifndef MEMORY_MEMORYCARD_H
#define MEMORY_MEMORYCARD_H
#include "imgui.h"
#include "glm/fwd.hpp"
#include "glm/vec3.hpp"
#include "glm/vec4.hpp"
class MemoryCard {
public:
    int cardId;
    glm::vec3 position;

    void SetColor();
    glm::vec4 GetColor();
    void Hide() {hidden = true;};
    void Show() {hidden = false;};
    void DisplayNumber(glm::mat4 mvp);
    bool IsHidden() const {return hidden;};
private:

    float fontSize = 32.0f;


    glm::vec4 color;
    bool hidden {true};
    glm::vec4 hiddenColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
    glm::vec4 GetColorFromInt(int num);

};


#endif //MEMORY_MEMORYCARD_H
