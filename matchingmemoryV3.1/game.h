#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>
#include <random>
#include "raylib.h"

class Game {
public:
    Game(int boardSize);

    void playGame();

private:
    int size;
    int cardSize;         // pixel size for card squares
    int margin;           // margin between cards
    int moves;
    int currentPlayer;
    int playerScores[2];
    std::vector<std::vector<char>> board;
    std::vector<std::vector<bool>> revealed;
    std::vector<std::vector<bool>> matched;
    std::mt19937 rng;

    int selectedRow1, selectedCol1;
    bool firstCardSelected;

    void initializeBoard();
    void drawBoard();
    void drawCard(int row, int col, bool faceUp);
    bool allCardsMatched();
    void switchPlayer();
    void resetSelection();

    bool isInsideCard(int mouseX, int mouseY, int row, int col);
    void handleClick(int mouseX, int mouseY);

    void drawScores();
    void drawEndScreen();
};

#endif
