#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include <chrono>
#include <random>
#include <vector>

enum class GameState {
    MainMenu,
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
    WaitingForTurn,
    ComputerTurn
};

enum class GameMode {
    PvP,
    PvE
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
    void resetPlacement(Board& board);
    void randomPlacement(Board& board);
    void computerTurn();
    bool computerSmartShoot();

    sf::RenderWindow window;
    Board player1Board;
    Board player2Board;
    GameState gameState;
    GameMode gameMode;
    bool isRunning;
    sf::Font font;
    sf::Text infoText;
    sf::Text instructionText;

    // Кнопки главного меню
    sf::RectangleShape pvpButton;
    sf::Text pvpButtonText;
    sf::RectangleShape pveButton;
    sf::Text pveButtonText;

    // Кнопки
    sf::RectangleShape button;
    sf::Text buttonText;
    sf::RectangleShape randomButton;
    sf::Text randomButtonText;
    sf::RectangleShape resetPlacementButton;
    sf::Text resetPlacementText;
    sf::RectangleShape confirmPlacementButton;
    sf::Text confirmPlacementText;
    sf::RectangleShape startBattleButton;
    sf::Text startBattleText;

    bool showPreview;
    sf::Vector2i mousePos;
    bool showRandomResult;
    bool clickCooldown;
    bool processingClick;

    std::chrono::steady_clock::time_point waitStartTime;
    bool isWaiting;
    float waitDuration;
    GameState nextStateAfterWait;
    int waitingPlayer;

    // Для компьютера
    sf::Vector2i lastComputerShot;
    bool showComputerShot;
    int computerHitCount;

    // Умный компьютер
    std::vector<sf::Vector2i> hitCells;
    std::vector<sf::Vector2i> possibleTargets;
    bool isHunting;
    sf::Vector2i huntDirection;
    int huntStep;
};