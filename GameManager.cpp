//
// Created by Korisnik on 12/13/2026.
//

#include "GameManager.h"

#include <format>
#include <iostream>
#include <map>
#include <ostream>
#include <random>

void GameManager::SquareClicked(int row, int column) {
    std::cout << Cards[row][column].cardId << std::endl;
    Cards[row][column].Show();
    /*showedCards.push(std::make_pair<int,int>(std::move(row),std::move(column)));
    if (showedCards.size() > 2) {
        std::pair<int,int> currentCard = showedCards.front();
        int x = currentCard.first;
        int y = currentCard.second;
        Cards[x][y].Hide();
        showedCards.pop();
    }*/
}

void GameManager::Setup() {
    CardIDs = std::vector<std::vector<int>> (s_CardsInRow,std::vector<int>(s_CardsInColumn, 0));
    Cards = std::vector<std::vector<MemoryCard>> (s_CardsInRow,std::vector<MemoryCard>(s_CardsInColumn, MemoryCard()));
    Randomize();

    for (int row = 0; row < s_CardsInRow; row++) {
        for (int column = 0; column < s_CardsInColumn; column++) {
            std::cout << CardIDs[row][column] << " ";
        }
        std::cout << std::endl;
    }
    for (int row = 0; row < s_CardsInRow; row++) {
        for (int column = 0; column < s_CardsInColumn; column++) {
            Cards[row][column].position = glm::vec3(150 * (row+1) + (10*(row)), (150 * (column+1)) + (10*(column)), 0);
            Cards[row][column].cardId = CardIDs[row][column];
            Cards[row][column].SetColor();
        }
    }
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
                std::cout << roll << std::endl;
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
