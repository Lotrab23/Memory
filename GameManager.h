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
    int s_CardsInRow;
    int s_CardsInColumn;
    void SquareClicked(int row, int column);

    void Setup();
    void NewGame(int NewGameRows, int NewGameColumns);

    void Randomize();
    std::vector<std::vector<MemoryCard*>> Cards;
    std::vector<std::vector<int>> CardIDs;

    GameManager();
    bool GetCompleted(){return Completed;}
private:
    void CheckIfCompleted();
    int pairsDone;
    bool Completed;
    std::pair<MemoryCard*, MemoryCard*> currentPair;
};


#endif //MEMORY_GAMEMANAGER_H
