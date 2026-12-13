//
// Created by Korisnik on 12/13/2026.
//

#include "MemoryCard.h"

#include "glm/fwd.hpp"
#include "glm/ext/matrix_transform.hpp"

void MemoryCard::SetColor() {
    color = GetColorFromInt(cardId);
}
glm::vec4 MemoryCard::GetColor() {
    return color;
}

glm::vec4 MemoryCard::GetColorFromInt(int num) {
    switch (num) {
        case 1:
            return glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
            break;
        case 2:
            return glm::vec4(0.0f, 1.0f, 0.0f, 1.0f);
            break;
        case 3:
            return glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);
            break;
        case 4:
            return glm::vec4(1.0f, 1.0f, 0.0f, 1.0f);
            break;
        case 5:
            return glm::vec4(0.0f, 1.0f, 1.0f, 1.0f);
            break;
        case 6:
            return glm::vec4(1.0f, 0.0f, 1.0f, 1.0f);
            break;
    }
}
