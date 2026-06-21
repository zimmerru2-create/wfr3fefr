#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include <chrono>

enum class GameState {
    Player1Confirm,
    Player1Placement,
    Player2Confirm,
    Player2Placement,
    Player1TurnConfirm,
    Player1Turn,
    Player2TurnConfirm,
    Player2Turn,
    Player1Hit,
    Player2Hit,
    GameOver,
    WaitingForTurn
};

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void update();
    void render();
    void updateInfoText();
    void drawShipList(sf::RenderWindow& window, Board& board, int offsetX);
    void resetGame();
    void switchToPlayer2Turn();
    void switchToPlayer1Turn();

    sf::RenderWindow window;
    Board player1Board;
    Board player2Board;
    GameState gameState;
    bool isRunning;
    sf::Font font;
    sf::Text infoText;
    sf::Text instructionText;
    sf::RectangleShape button;
    sf::Text buttonText;
    bool showPreview;
    sf::Vector2i mousePos;

    // Для задержки без блокировки
    std::chrono::steady_clock::time_point waitStartTime;
    bool isWaiting;
    float waitDuration;
    GameState nextStateAfterWait;
    int waitingPlayer;
};