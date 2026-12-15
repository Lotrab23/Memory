//
// Created by Korisnik on 12/13/2026.
//

#ifndef MEMORY_GAMEMANAGER_H
#define MEMORY_GAMEMANAGER_H


#include <vector>

#include "MemoryCard.h"
#include <queue>

class GameManager {
public:
    int s_CardsInRow = 2;
    int s_CardsInColumn = 2;
    void SquareClicked(int row, int column);

    void Setup();

    void Randomize();
    std::vector<std::vector<MemoryCard*>> Cards;
    std::vector<std::vector<int>> CardIDs;
private:
    std::pair<MemoryCard*, MemoryCard*> currentPair;
};


#endif //MEMORY_GAMEMANAGER_H
