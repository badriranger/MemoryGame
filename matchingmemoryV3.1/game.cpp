#include "game.h"
#include <algorithm>
#include <iostream>

Game::Game(int boardSize) : size(boardSize), moves(0), currentPlayer(0), firstCardSelected(false) {
    playerScores[0] = 0;
    playerScores[1] = 0;

    std::random_device rd;
    rng = std::mt19937(rd());

    initializeBoard();

    revealed.resize(size, std::vector<bool>(size, false));
    matched.resize(size, std::vector<bool>(size, false));

    cardSize = 80;
    margin = 10;

    selectedRow1 = selectedCol1 = -1;
}

void Game::initializeBoard() {
    std::vector<char> cards;
    int numPairs = (size * size) / 2;

    for (int i = 0; i < numPairs; ++i) {
        char letter = 'A' + i;
        cards.push_back(letter);
        cards.push_back(letter);
    }

    std::shuffle(cards.begin(), cards.end(), rng);

    board.resize(size, std::vector<char>(size));
    int index = 0;
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            board[row][col] = cards[index++];
        }
    }
}

bool Game::allCardsMatched() {
    for (int row = 0; row < size; ++row)
        for (int col = 0; col < size; ++col)
            if (!matched[row][col])
                return false;
    return true;
}

void Game::switchPlayer() {
    currentPlayer = 1 - currentPlayer;
}

void Game::resetSelection() {
    firstCardSelected = false;
    selectedRow1 = selectedCol1 = -1;
}

bool Game::isInsideCard(int mouseX, int mouseY, int row, int col) {
    int x = margin + col * (cardSize + margin);
    int y = margin + row * (cardSize + margin);
    return (mouseX >= x && mouseX <= x + cardSize && mouseY >= y && mouseY <= y + cardSize);
}

void Game::drawCard(int row, int col, bool faceUp) {
    int x = margin + col * (cardSize + margin);
    int y = margin + row * (cardSize + margin);

    if (matched[row][col]) {
        DrawRectangle(x, y, cardSize, cardSize, DARKGREEN);
        DrawText(std::string(1, board[row][col]).c_str(), x + cardSize / 3, y + cardSize / 4, 40, LIGHTGRAY);
    }
    else if (faceUp) {
        DrawRectangle(x, y, cardSize, cardSize, RAYWHITE);
        DrawRectangleLines(x, y, cardSize, cardSize, BLACK);
        DrawText(std::string(1, board[row][col]).c_str(), x + cardSize / 3, y + cardSize / 4, 40, BLACK);
    }
    else {
        DrawRectangle(x, y, cardSize, cardSize, DARKGRAY);
        DrawRectangleLines(x, y, cardSize, cardSize, BLACK);
    }
}

void Game::drawBoard() {
    for (int row = 0; row < size; ++row) {
        for (int col = 0; col < size; ++col) {
            bool faceUp = revealed[row][col];
            drawCard(row, col, faceUp);
        }
    }
}

void Game::drawScores() {
    DrawText(TextFormat("Player 1 (Red): %d", playerScores[0]), 10, size * (cardSize + margin) + 20, 20, RED);
    DrawText(TextFormat("Player 2 (Blue): %d", playerScores[1]), 10, size * (cardSize + margin) + 50, 20, BLUE);
    DrawText(TextFormat("Moves: %d", moves), 10, size * (cardSize + margin) + 80, 20, BLACK);
    DrawText(TextFormat("Player %d's turn", currentPlayer + 1), 10, size * (cardSize + margin) + 110, 20, currentPlayer == 0 ? RED : BLUE);
}

void Game::drawEndScreen() {
    ClearBackground(RAYWHITE);

    std::string winnerText;
    if (playerScores[0] > playerScores[1])
        winnerText = "Player 1 (Red) Wins! ??";
    else if (playerScores[1] > playerScores[0])
        winnerText = "Player 2 (Blue) Wins! ??";
    else
        winnerText = "It's a tie! ??";

    DrawText("Game Over!", 200, 100, 50, DARKGRAY);
    DrawText(winnerText.c_str(), 150, 200, 40, BLACK);
    DrawText(TextFormat("Final Scores - Player 1: %d  Player 2: %d", playerScores[0], playerScores[1]), 50, 300, 30, BLACK);
    DrawText("Press ESC to quit", 180, 400, 20, DARKGRAY);
}

void Game::handleClick(int mouseX, int mouseY) {
    if (firstCardSelected) {
        // Check second card
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (!revealed[row][col] && isInsideCard(mouseX, mouseY, row, col)) {
                    revealed[row][col] = true;
                    moves++;

                    if (board[row][col] == board[selectedRow1][selectedCol1]) {
                        // Match found
                        matched[row][col] = true;
                        matched[selectedRow1][selectedCol1] = true;
                        playerScores[currentPlayer]++;
                        resetSelection();
                    }
                    else {
                        // Not match: delay and then hide cards and switch player
                        // We'll handle delay outside
                        firstCardSelected = false; // temporarily disable input to show mismatch
                        // save second card position to hide later
                        selectedRow1 = row;
                        selectedCol1 = col;
                    }
                    return;
                }
            }
        }
    }
    else {
        // Check first card
        for (int row = 0; row < size; ++row) {
            for (int col = 0; col < size; ++col) {
                if (!revealed[row][col] && isInsideCard(mouseX, mouseY, row, col)) {
                    revealed[row][col] = true;
                    selectedRow1 = row;
                    selectedCol1 = col;
                    firstCardSelected = true;
                    return;
                }
            }
        }
    }
}

void Game::playGame() {
    InitWindow(margin * 2 + size * (cardSize + margin), margin * 2 + size * (cardSize + margin) + 150, "2-Player Memory Game");

    SetTargetFPS(60);

    bool gameOver = false;
    bool showingMismatch = false;
    int mismatchRow1 = -1, mismatchCol1 = -1;
    int mismatchRow2 = -1, mismatchCol2 = -1;
    float mismatchTimer = 0.0f;

    while (!WindowShouldClose()) {
        if (!gameOver) {
            if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                int mouseX = GetMouseX();
                int mouseY = GetMouseY();

                if (!showingMismatch) {
                    if (firstCardSelected) {
                        // second card
                        for (int row = 0; row < size; ++row) {
                            for (int col = 0; col < size; ++col) {
                                if (!revealed[row][col] && isInsideCard(mouseX, mouseY, row, col)) {
                                    revealed[row][col] = true;
                                    moves++;

                                    if (board[row][col] == board[selectedRow1][selectedCol1]) {
                                        matched[row][col] = true;
                                        matched[selectedRow1][selectedCol1] = true;
                                        playerScores[currentPlayer]++;
                                        resetSelection();
                                    }
                                    else {
                                        // Show mismatch for 1.5 seconds
                                        showingMismatch = true;
                                        mismatchTimer = 1.5f;
                                        mismatchRow1 = selectedRow1;
                                        mismatchCol1 = selectedCol1;
                                        mismatchRow2 = row;
                                        mismatchCol2 = col;
                                    }
                                    goto afterClick;
                                }
                            }
                        }
                    }
                    else {
                        // first card
                        for (int row = 0; row < size; ++row) {
                            for (int col = 0; col < size; ++col) {
                                if (!revealed[row][col] && isInsideCard(mouseX, mouseY, row, col)) {
                                    revealed[row][col] = true;
                                    selectedRow1 = row;
                                    selectedCol1 = col;
                                    firstCardSelected = true;
                                    goto afterClick;
                                }
                            }
                        }
                    }
                }
            afterClick:;
            }

            if (showingMismatch) {
                mismatchTimer -= GetFrameTime();
                if (mismatchTimer <= 0) {
                    // Hide mismatched cards
                    revealed[mismatchRow1][mismatchCol1] = false;
                    revealed[mismatchRow2][mismatchCol2] = false;
                    showingMismatch = false;
                    resetSelection();
                    switchPlayer();
                }
            }

            gameOver = allCardsMatched();
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        if (!gameOver) {
            drawBoard();
            drawScores();
            if (!firstCardSelected && !showingMismatch) {
                DrawText("Click a card to reveal", 10, size * (cardSize + margin) + 140, 20, DARKGRAY);
            }
        }
        else {
            drawEndScreen();
        }

        EndDrawing();
    }

    CloseWindow();
}
