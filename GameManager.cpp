//
// Created by Korisnik on 12/13/2026.
//

#include "GameManager.h"

#include <format>
#include <iostream>
#include <map>
#include <ostream>
#include <random>

GameManager::GameManager() : s_CardsInRow(4), s_CardsInColumn(4) {
}


void GameManager::SquareClicked(int row, int column) {
    if (Cards[row][column]->IsHidden()) {
        if (currentPair.second != nullptr) {
            if (currentPair.first->cardId != currentPair.second->cardId) {
                currentPair.first->Hide();
                currentPair.second->Hide();
            }
            currentPair.first = nullptr;
            currentPair.second = nullptr;
        }
        Cards[row][column]->Show();
        if (currentPair.first == nullptr) {
            currentPair.first = Cards[row][column];
        }
        else if (currentPair.second == nullptr) {
            currentPair.second = Cards[row][column];
            if (currentPair.first->cardId == currentPair.second->cardId) {
                pairsDone++;
                if (pairsDone == s_CardsInRow * s_CardsInColumn / 2) {
                    Completed = true;
                }
            }
        }
    }

}

void GameManager::Setup() {
    CardIDs = std::vector<std::vector<int>> (s_CardsInRow,std::vector<int>(s_CardsInColumn, 0));
    for (int row = 0; row < s_CardsInRow; row++) {
        Cards.emplace_back();
        for (int column = 0; column < s_CardsInColumn; column++) {
            Cards[row].push_back(new MemoryCard());
        }
    }


    Randomize();

    for (int row = 0; row < s_CardsInRow; row++) {
        for (int column = 0; column < s_CardsInColumn; column++) {
            Cards[row][column]->position = glm::vec3(250+ 150 * (row+1) + (10*(row)), (150 * (column+1)) + (10*(column)), 0);
            Cards[row][column]->cardId = CardIDs[row][column];
            Cards[row][column]->SetColor();
        }
    }

}
void GameManager::NewGame(int NewGameRows, int NewGameColumns) {
    pairsDone = 0;
    Completed = false;
    s_CardsInColumn = NewGameRows;
    s_CardsInRow = NewGameColumns;
    currentPair.first = nullptr;
    currentPair.second = nullptr;
    Cards.clear();
    Setup();
}

void GameManager::Randomize() {
    time_t timestamp;
    time(&timestamp);
    std::default_random_engine generator;
    generator.seed(timestamp);
    int possibleNumbers = s_CardsInRow * s_CardsInColumn / 2;
    std::uniform_int_distribution<int> distribution(1, possibleNumbers);

    std::map<int, int> generated;
    for (int i = 1; i <= possibleNumbers; i++) {
        generated[i] = 0;
    }
    for (int i = 0; i < s_CardsInRow; i++) {
        for (int j = 0; j < s_CardsInColumn; j++) {
            while (true)
            {
                int roll = distribution(generator);
                if (generated.find(roll)->second == 2) {
                }
                else {
                    CardIDs[i][j] = roll;
                    generated.find(roll)->second++;
                    break;
                }
            }
        }
    }
}


