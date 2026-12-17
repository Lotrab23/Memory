//
// Created by Korisnik on 12/13/2026.
//

#include "GameManager.h"

#include <format>
#include <iostream>
#include <map>
#include <ostream>
#include <random>
#include <stdlib.h>

GameManager::GameManager() : m_Columns(4), m_Rows(4) {
}


void GameManager::SquareClicked(int column, int row) {
    if (Cards[column][row]->IsHidden()) {
        if (currentPair.second != nullptr) {
            if (currentPair.first->cardId != currentPair.second->cardId) {
                currentPair.first->Hide();
                currentPair.second->Hide();
            }
            currentPair.first = nullptr;
            currentPair.second = nullptr;
        }
        Cards[column][row]->Show();
        if (currentPair.first == nullptr) {
            currentPair.first = Cards[column][row];
        }
        else if (currentPair.second == nullptr) {
            currentPair.second = Cards[column][row];
            if (currentPair.first->cardId == currentPair.second->cardId) {
                pairsDone++;
                if (pairsDone == m_Columns * m_Rows / 2) {
                    Completed = true;
                }
            }
        }
    }

}

void GameManager::Setup() {
    CardIDs = std::vector<std::vector<int>> (m_Columns,std::vector<int>(m_Rows, 0));
    for (int row = 0; row < m_Columns; row++) {
        Cards.emplace_back();
        for (int column = 0; column < m_Rows; column++) {
            Cards[row].push_back(new MemoryCard());
        }
    }


    Randomize();

    for (int row = 0; row < m_Columns; row++) {
        for (int column = 0; column < m_Rows; column++) {
            Cards[row][column]->position = glm::vec3(250+ 150 * (row+1) + (10*(row)), (150 * (column+1)) + (10*(column)), 0);
            Cards[row][column]->cardId = CardIDs[row][column];
            Cards[row][column]->SetColor();
        }
    }

}
void GameManager::NewGame(int NewGameRows, int NewGameColumns) {
    pairsDone = 0;
    Completed = false;
    m_Rows = NewGameRows;
    m_Columns = NewGameColumns;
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
    std::uniform_int_distribution<int> seedRandomizer(1,200);
    generator.seed(timestamp * seedRandomizer(generator));
    int possibleNumbers = m_Columns * m_Rows / 2;
    std::uniform_int_distribution<int> distribution(1, possibleNumbers);

    std::map<int, int> generated;
    for (int i = 1; i <= possibleNumbers; i++) {
        generated[i] = 0;
    }
    srand(time(0));
    for (int i = 0; i < m_Columns; i++) {
        for (int j = 0; j < m_Rows; j++) {
            while (true)
            {
                int roll = rand() % (possibleNumbers) + 1;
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


