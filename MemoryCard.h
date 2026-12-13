//
// Created by Korisnik on 12/13/2026.
//

#ifndef MEMORY_MEMORYCARD_H
#define MEMORY_MEMORYCARD_H
#include "glm/vec3.hpp"
#include "glm/vec4.hpp"


class MemoryCard {
public:
    int cardId;
    glm::vec3 position;

    void SetColor();
    glm::vec4 GetColor();

private:
    glm::vec4 color;

    glm::vec4 GetColorFromInt(int num);

};


#endif //MEMORY_MEMORYCARD_H
