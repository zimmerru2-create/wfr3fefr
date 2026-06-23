#include "Game.h"
#include <random>

Game::Game()
    : window(sf::VideoMode(1100, 750), "Sea Battle", sf::Style::Close)
    , gameState(GameState::MainMenu)
    , gameMode(GameMode::PvP)
    , isRunning(true)
    , showPreview(false)
    , isWaiting(false)
    , waitDuration(0.8f)
    , waitingPlayer(1)
    , showRandomResult(false)
    , clickCooldown(false)
    , processingClick(false)
    , showComputerShot(false)
    , computerHitCount(0)
    , isHunting(false)
    , huntStep(0) {
    
    window.setFramerateLimit(60);
    
    bool fontLoaded = false;
    if (font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.loadFromFile("arial.ttf")) {
        fontLoaded = true;
    }
    
    player1Board.setFont(font);
    player2Board.setFont(font);
    
    infoText.setFont(font);
    infoText.setCharacterSize(40);
    infoText.setFillColor(sf::Color(255, 215, 0));
    infoText.setStyle(sf::Text::Bold);
    infoText.setPosition(400, 80);
    infoText.setString("SEA BATTLE");
    
    instructionText.setFont(font);
    instructionText.setCharacterSize(20);
    instructionText.setFillColor(sf::Color(220, 220, 255));
    instructionText.setPosition(370, 150);
    instructionText.setString("");
    
    pvpButton.setSize(sf::Vector2f(340, 65));
    pvpButton.setPosition(380, 280);
    pvpButton.setFillColor(sf::Color(30, 100, 200));
    pvpButton.setOutlineThickness(3);
    pvpButton.setOutlineColor(sf::Color(255, 215, 0));
    
    pvpButtonText.setFont(font);
    pvpButtonText.setCharacterSize(24);
    pvpButtonText.setFillColor(sf::Color::White);
    pvpButtonText.setStyle(sf::Text::Bold);
    pvpButtonText.setPosition(425, 296);
    pvpButtonText.setString("PLAYER vs PLAYER");
    
    pveButton.setSize(sf::Vector2f(340, 65));
    pveButton.setPosition(380, 370);
    pveButton.setFillColor(sf::Color(200, 80, 0));
    pveButton.setOutlineThickness(3);
    pveButton.setOutlineColor(sf::Color(255, 215, 0));
    
    pveButtonText.setFont(font);
    pveButtonText.setCharacterSize(24);
    pveButtonText.setFillColor(sf::Color::White);
    pveButtonText.setStyle(sf::Text::Bold);
    pveButtonText.setPosition(420, 386);
    pveButtonText.setString("PLAYER vs COMPUTER");
    
    button.setSize(sf::Vector2f(280, 60));
    button.setPosition(410, 380);
    button.setFillColor(sf::Color(0, 180, 80));
    button.setOutlineThickness(3);
    button.setOutlineColor(sf::Color(255, 215, 0));
    
    buttonText.setFont(font);
    buttonText.setCharacterSize(24);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setStyle(sf::Text::Bold);
    buttonText.setPosition(430, 396);
    buttonText.setString("I AM PLAYER 1");
    
    randomButton.setSize(sf::Vector2f(180, 45));
    randomButton.setPosition(30, 640);
    randomButton.setFillColor(sf::Color(0, 100, 200));
    randomButton.setOutlineThickness(2);
    randomButton.setOutlineColor(sf::Color::White);
    
    randomButtonText.setFont(font);
    randomButtonText.setCharacterSize(16);
    randomButtonText.setFillColor(sf::Color::White);
    randomButtonText.setStyle(sf::Text::Bold);
    randomButtonText.setPosition(55, 653);
    randomButtonText.setString("RANDOM");
    
    resetPlacementButton.setSize(sf::Vector2f(180, 45));
    resetPlacementButton.setPosition(230, 640);
    resetPlacementButton.setFillColor(sf::Color(200, 50, 50));
    resetPlacementButton.setOutlineThickness(2);
    resetPlacementButton.setOutlineColor(sf::Color::White);
    
    resetPlacementText.setFont(font);
    resetPlacementText.setCharacterSize(16);
    resetPlacementText.setFillColor(sf::Color::White);
    resetPlacementText.setStyle(sf::Text::Bold);
    resetPlacementText.setPosition(275, 653);
    resetPlacementText.setString("RESET");
    
    confirmPlacementButton.setSize(sf::Vector2f(180, 45));
    confirmPlacementButton.setPosition(430, 640);
    confirmPlacementButton.setFillColor(sf::Color(0, 200, 100));
    confirmPlacementButton.setOutlineThickness(2);
    confirmPlacementButton.setOutlineColor(sf::Color::White);
    
    confirmPlacementText.setFont(font);
    confirmPlacementText.setCharacterSize(16);
    confirmPlacementText.setFillColor(sf::Color::White);
    confirmPlacementText.setStyle(sf::Text::Bold);
    confirmPlacementText.setPosition(460, 653);
    confirmPlacementText.setString("CONFIRM");
    
    startBattleButton.setSize(sf::Vector2f(240, 55));
    startBattleButton.setPosition(430, 420);
    startBattleButton.setFillColor(sf::Color(200, 150, 0));
    startBattleButton.setOutlineThickness(3);
    startBattleButton.setOutlineColor(sf::Color(255, 215, 0));
    
    startBattleText.setFont(font);
    startBattleText.setCharacterSize(22);
    startBattleText.setFillColor(sf::Color::White);
    startBattleText.setStyle(sf::Text::Bold);
    startBattleText.setPosition(445, 434);
    startBattleText.setString("START BATTLE");
    
    resetGame();
}

void Game::resetGame() {
    player1Board.reset();
    player2Board.reset();
    gameState = GameState::MainMenu;
    player1Board.showShips();
    player2Board.showShips();
    isWaiting = false;
    waitingPlayer = 1;
    showRandomResult = false;
    clickCooldown = false;
    processingClick = false;
    showComputerShot = false;
    computerHitCount = 0;
    
    hitCells.clear();
    possibleTargets.clear();
    isHunting = false;
    huntDirection = {0, 0};
    huntStep = 0;
    
    updateInfoText();
}

void Game::resetPlacement(Board& board) {
    board.reset();
    board.showShips();
    showRandomResult = false;
    updateInfoText();
}

void Game::randomPlacement(Board& board) {
    board.reset();
    
    std::vector<int> shipSizes = {4, 3, 3, 2, 2, 2, 1, 1, 1, 1};
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 9);
    std::uniform_int_distribution<> disDir(0, 1);
    
    board.showShips();
    
    for (int size : shipSizes) {
        bool placed = false;
        int attempts = 0;
        
        while (!placed && attempts < 1000) {
            int row = dis(gen);
            int col = dis(gen);
            bool horizontal = disDir(gen) == 0;
            
            if (board.placeShip(row, col, size, horizontal)) {
                placed = true;
            }
            attempts++;
        }
    }
    
    board.setCurrentShipIndex(0);
    showRandomResult = true;
}

bool Game::computerSmartShoot() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 9);
    
    int row, col;
    bool validShot = false;
    int attempts = 0;
    
    if (!possibleTargets.empty()) {
        row = possibleTargets[0].x;
        col = possibleTargets[0].y;
        possibleTargets.erase(possibleTargets.begin());
        
        int offsetX = 50;
        int x = offsetX + col * 40 + 20;
        int y = 50 + row * 40 + 20;
        
        if (player1Board.canShoot(x, y, offsetX)) {
            validShot = true;
        } else {
            return computerSmartShoot();
        }
    }
    
    if (!validShot) {
        while (!validShot && attempts < 100) {
            row = dis(gen);
            col = dis(gen);
            
            int offsetX = 50;
            int x = offsetX + col * 40 + 20;
            int y = 50 + row * 40 + 20;
            
            if (player1Board.canShoot(x, y, offsetX)) {
                validShot = true;
            }
            attempts++;
        }
    }
    
    if (!validShot) {
        showComputerShot = false;
        isHunting = false;
        hitCells.clear();
        possibleTargets.clear();
        gameState = GameState::Player1Turn;
        updateInfoText();
        return false;
    }
    
    int offsetX = 50;
    int x = offsetX + col * 40 + 20;
    int y = 50 + row * 40 + 20;
    
    lastComputerShot.x = row;
    lastComputerShot.y = col;
    showComputerShot = true;
    
    bool hit = player1Board.shootAt(x, y, offsetX);
    
    if (hit) {
        hitCells.push_back({row, col});
        
        bool shipSunk = true;
        for (int dr = -1; dr <= 1; ++dr) {
            for (int dc = -1; dc <= 1; ++dc) {
                if (dr == 0 && dc == 0) continue;
                int r = row + dr;
                int c = col + dc;
                if (r >= 0 && r < 10 && c >= 0 && c < 10) {
                    CellState state = player1Board.getCellState(r, c);
                    if (state == CellState::Ship) {
                        shipSunk = false;
                        break;
                    }
                }
            }
            if (!shipSunk) break;
        }
        
        if (shipSunk) {
            hitCells.clear();
            possibleTargets.clear();
            isHunting = false;
        } else {
            if (hitCells.size() == 1) {
                sf::Vector2i dirs[] = {{-1,0}, {1,0}, {0,-1}, {0,1}};
                for (auto dir : dirs) {
                    int r = row + dir.x;
                    int c = col + dir.y;
                    if (r >= 0 && r < 10 && c >= 0 && c < 10) {
                        int offsetX2 = 50;
                        int x2 = offsetX2 + c * 40 + 20;
                        int y2 = 50 + r * 40 + 20;
                        if (player1Board.canShoot(x2, y2, offsetX2)) {
                            possibleTargets.push_back({r, c});
                        }
                    }
                }
                isHunting = true;
            } else if (hitCells.size() >= 2) {
                bool sameRow = true;
                bool sameCol = true;
                int firstRow = hitCells[0].x;
                int firstCol = hitCells[0].y;
                
                for (auto cell : hitCells) {
                    if (cell.x != firstRow) sameRow = false;
                    if (cell.y != firstCol) sameCol = false;
                }
                
                possibleTargets.clear();
                
                if (sameRow) {
                    int minCol = 999, maxCol = -1;
                    for (auto cell : hitCells) {
                        if (cell.y < minCol) minCol = cell.y;
                        if (cell.y > maxCol) maxCol = cell.y;
                    }
                    
                    if (minCol > 0) {
                        int r = firstRow;
                        int c = minCol - 1;
                        int offsetX2 = 50;
                        int x2 = offsetX2 + c * 40 + 20;
                        int y2 = 50 + r * 40 + 20;
                        if (player1Board.canShoot(x2, y2, offsetX2)) {
                            possibleTargets.push_back({r, c});
                        }
                    }
                    
                    if (maxCol < 9) {
                        int r = firstRow;
                        int c = maxCol + 1;
                        int offsetX2 = 50;
                        int x2 = offsetX2 + c * 40 + 20;
                        int y2 = 50 + r * 40 + 20;
                        if (player1Board.canShoot(x2, y2, offsetX2)) {
                            possibleTargets.push_back({r, c});
                        }
                    }
                    
                    if (possibleTargets.empty()) {
                        int firstHitRow = hitCells[0].x;
                        int firstHitCol = hitCells[0].y;
                        
                        if (firstHitRow > 0) {
                            int r = firstHitRow - 1;
                            int c = firstHitCol;
                            int offsetX2 = 50;
                            int x2 = offsetX2 + c * 40 + 20;
                            int y2 = 50 + r * 40 + 20;
                            if (player1Board.canShoot(x2, y2, offsetX2)) {
                                possibleTargets.push_back({r, c});
                            }
                        }
                        if (firstHitRow < 9) {
                            int r = firstHitRow + 1;
                            int c = firstHitCol;
                            int offsetX2 = 50;
                            int x2 = offsetX2 + c * 40 + 20;
                            int y2 = 50 + r * 40 + 20;
                            if (player1Board.canShoot(x2, y2, offsetX2)) {
                                possibleTargets.push_back({r, c});
                            }
                        }
                    }
                    
                } else if (sameCol) {
                    int minRow = 999, maxRow = -1;
                    for (auto cell : hitCells) {
                        if (cell.x < minRow) minRow = cell.x;
                        if (cell.x > maxRow) maxRow = cell.x;
                    }
                    
                    if (minRow > 0) {
                        int r = minRow - 1;
                        int c = firstCol;
                        int offsetX2 = 50;
                        int x2 = offsetX2 + c * 40 + 20;
                        int y2 = 50 + r * 40 + 20;
                        if (player1Board.canShoot(x2, y2, offsetX2)) {
                            possibleTargets.push_back({r, c});
                        }
                    }
                    
                    if (maxRow < 9) {
                        int r = maxRow + 1;
                        int c = firstCol;
                        int offsetX2 = 50;
                        int x2 = offsetX2 + c * 40 + 20;
                        int y2 = 50 + r * 40 + 20;
                        if (player1Board.canShoot(x2, y2, offsetX2)) {
                            possibleTargets.push_back({r, c});
                        }
                    }
                    
                    if (possibleTargets.empty()) {
                        int firstHitRow = hitCells[0].x;
                        int firstHitCol = hitCells[0].y;
                        
                        if (firstHitCol > 0) {
                            int r = firstHitRow;
                            int c = firstHitCol - 1;
                            int offsetX2 = 50;
                            int x2 = offsetX2 + c * 40 + 20;
                            int y2 = 50 + r * 40 + 20;
                            if (player1Board.canShoot(x2, y2, offsetX2)) {
                                possibleTargets.push_back({r, c});
                            }
                        }
                        if (firstHitCol < 9) {
                            int r = firstHitRow;
                            int c = firstHitCol + 1;
                            int offsetX2 = 50;
                            int x2 = offsetX2 + c * 40 + 20;
                            int y2 = 50 + r * 40 + 20;
                            if (player1Board.canShoot(x2, y2, offsetX2)) {
                                possibleTargets.push_back({r, c});
                            }
                        }
                    }
                }
                isHunting = true;
            }
        }
        
        if (player1Board.checkWin()) {
            gameState = GameState::GameOver;
            infoText.setString("COMPUTER WINS!");
            instructionText.setString("Press R to restart");
            return true;
        }
        
        gameState = GameState::ComputerTurn;
        isWaiting = true;
        waitStartTime = std::chrono::steady_clock::now();
        waitDuration = 0.5f;
        nextStateAfterWait = GameState::ComputerTurn;
        updateInfoText();
        return true;
        
    } else {
        showComputerShot = false;
        
        if (isHunting && !possibleTargets.empty()) {
            gameState = GameState::Player1Turn;
            updateInfoText();
            return false;
        }
        
        if (isHunting && possibleTargets.empty()) {
            isHunting = false;
            hitCells.clear();
            possibleTargets.clear();
            gameState = GameState::Player1Turn;
            updateInfoText();
            return false;
        }
        
        gameState = GameState::Player1Turn;
        updateInfoText();
        return false;
    }
}

void Game::computerTurn() {
    computerSmartShoot();
}

void Game::run() {
    while (window.isOpen() && isRunning) {
        handleEvents();
        update();
        render();
    }
}

void Game::updateInfoText() {
    std::string text;
    std::string instruction;
    std::string buttonLabel;
    
    switch (gameState) {
        case GameState::MainMenu:
            return;
            
        case GameState::Player1Confirm:
            text = "PLAYER 1";
            instruction = "Press the button when you are ready";
            buttonLabel = "I AM PLAYER 1";
            break;
            
        case GameState::Player1Placement:
            text = "PLAYER 1 - Place your ships";
            instruction = "Click on board | SPACE to rotate | Use buttons below";
            buttonLabel = "";
            break;
            
        case GameState::Player2Confirm:
            text = "PLAYER 2";
            instruction = "Press the button when you are ready";
            buttonLabel = "I AM PLAYER 2";
            break;
            
        case GameState::Player2Placement:
            text = "PLAYER 2 - Place your ships";
            instruction = "Click on board | SPACE to rotate | Use buttons below";
            buttonLabel = "";
            break;
            
        case GameState::Player1TurnConfirm:
            text = "PLAYER 1 - Your turn!";
            instruction = "Press START BATTLE to begin";
            buttonLabel = "";
            break;
            
        case GameState::Player1Turn:
            if (gameMode == GameMode::PvP) {
                text = "PLAYER 1 - Your turn!";
                instruction = "Click on RIGHT board to shoot";
            } else {
                text = "PLAYER 1 - Your turn!";
                instruction = "Click on RIGHT board to shoot";
            }
            buttonLabel = "";
            break;
            
        case GameState::Player1Hit:
            text = "HIT!";
            instruction = "You hit! Shoot again!";
            buttonLabel = "";
            break;
            
        case GameState::WaitingForTurn:
            text = "Miss! Switching turn...";
            instruction = "";
            buttonLabel = "";
            break;
            
        case GameState::Player2TurnConfirm:
            text = "PLAYER 2 - Your turn!";
            instruction = "Press START BATTLE to begin";
            buttonLabel = "";
            break;
            
        case GameState::Player2Turn:
            text = "PLAYER 2 - Your turn!";
            instruction = "Click on RIGHT board to shoot";
            buttonLabel = "";
            break;
            
        case GameState::Player2Hit:
            text = "HIT!";
            instruction = "You hit! Shoot again!";
            buttonLabel = "";
            break;
            
        case GameState::ComputerTurn:
            text = "COMPUTER is shooting...";
            instruction = "";
            buttonLabel = "";
            break;
            
        case GameState::GameOver:
            text = "GAME OVER!";
            instruction = "Press R to restart";
            buttonLabel = "";
            break;
    }
    
    infoText.setString(text);
    instructionText.setString(instruction);
    buttonText.setString(buttonLabel);
}

void Game::drawShipList(sf::RenderWindow& window, Board& board, int offsetX) {
    auto ships = board.getShipsList();
    float y = 130.0f;
    
    sf::Text title;
    title.setFont(font);
    title.setCharacterSize(14);
    title.setFillColor(sf::Color(200, 200, 255));
    title.setPosition(static_cast<float>(offsetX + 5), 105);
    title.setString("SHIPS TO PLACE:");
    window.draw(title);
    
    for (int i = 0; i < static_cast<int>(ships.size()); ++i) {
        if (ships[i].isPlaced) {
            continue;
        }
        
        sf::RectangleShape shipRect;
        shipRect.setSize(sf::Vector2f(30.0f + static_cast<float>(ships[i].size) * 15.0f, 20.0f));
        shipRect.setPosition(static_cast<float>(offsetX + 5), y);
        
        if (i == board.getCurrentShipIndex()) {
            shipRect.setFillColor(sf::Color(255, 200, 100));
            shipRect.setOutlineThickness(2);
            shipRect.setOutlineColor(sf::Color(255, 215, 0));
        } else {
            shipRect.setFillColor(sf::Color(100, 100, 180));
            shipRect.setOutlineThickness(1);
            shipRect.setOutlineColor(sf::Color(150, 150, 200));
        }
        
        window.draw(shipRect);
        
        sf::Text sizeText;
        sizeText.setFont(font);
        sizeText.setCharacterSize(12);
        sizeText.setFillColor(sf::Color::White);
        sizeText.setPosition(static_cast<float>(offsetX + 10), y + 2.0f);
        sizeText.setString(std::to_string(ships[i].size));
        window.draw(sizeText);
        
        y += 25.0f;
    }
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            isRunning = false;
        }
        
        if (event.type == sf::Event::MouseMoved) {
            mousePos.x = event.mouseMove.x;
            mousePos.y = event.mouseMove.y;
            showPreview = true;
            
            if (gameState == GameState::MainMenu) {
                if (pvpButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    pvpButton.setFillColor(sf::Color(50, 150, 255));
                } else {
                    pvpButton.setFillColor(sf::Color(30, 100, 200));
                }
                
                if (pveButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    pveButton.setFillColor(sf::Color(255, 130, 0));
                } else {
                    pveButton.setFillColor(sf::Color(200, 80, 0));
                }
            }
            
            if (gameState == GameState::Player1Confirm || gameState == GameState::Player2Confirm) {
                if (button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    button.setFillColor(sf::Color(0, 220, 100));
                } else {
                    button.setFillColor(sf::Color(0, 180, 80));
                }
            }
            
            if (gameState == GameState::Player1TurnConfirm || gameState == GameState::Player2TurnConfirm) {
                if (startBattleButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    startBattleButton.setFillColor(sf::Color(255, 200, 0));
                } else {
                    startBattleButton.setFillColor(sf::Color(200, 150, 0));
                }
            }
            
            if (gameState == GameState::Player1Placement || gameState == GameState::Player2Placement) {
                if (randomButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    randomButton.setFillColor(sf::Color(0, 150, 255));
                } else {
                    randomButton.setFillColor(sf::Color(0, 100, 200));
                }
                
                if (resetPlacementButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    resetPlacementButton.setFillColor(sf::Color(255, 80, 80));
                } else {
                    resetPlacementButton.setFillColor(sf::Color(200, 50, 50));
                }
                
                if (confirmPlacementButton.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    confirmPlacementButton.setFillColor(sf::Color(0, 255, 150));
                } else {
                    confirmPlacementButton.setFillColor(sf::Color(0, 200, 100));
                }
            }
        }
        
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::R) {
                resetGame();
            }
            
            if (event.key.code == sf::Keyboard::Space) {
                if (gameState == GameState::Player1Placement) {
                    player1Board.toggleOrientation();
                } else if (gameState == GameState::Player2Placement) {
                    player2Board.toggleOrientation();
                }
                updateInfoText();
            }
        }
        
        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                if (clickCooldown || processingClick) {
                    return;
                }
                processingClick = true;
                
                int x = event.mouseButton.x;
                int y = event.mouseButton.y;
                
                if (gameState == GameState::MainMenu) {
                    if (pvpButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameMode = GameMode::PvP;
                        gameState = GameState::Player1Confirm;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                    if (pveButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameMode = GameMode::PvE;
                        randomPlacement(player2Board);
                        player2Board.hideShips();
                        gameState = GameState::Player1Confirm;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                }
                
                if (gameState == GameState::Player1Confirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player1Placement;
                        showRandomResult = false;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                } else if (gameState == GameState::Player2Confirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player2Placement;
                        showRandomResult = false;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                } else if (gameState == GameState::Player1TurnConfirm) {
                    if (startBattleButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player1Turn;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                } else if (gameState == GameState::Player2TurnConfirm) {
                    if (startBattleButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player2Turn;
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                }
                
                if (gameState == GameState::Player1Placement) {
                    if (randomButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        randomPlacement(player1Board);
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                    if (resetPlacementButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        resetPlacement(player1Board);
                        processingClick = false;
                        return;
                    }
                    if (confirmPlacementButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        if (player1Board.isAllShipsPlaced()) {
                            if (gameMode == GameMode::PvP) {
                                gameState = GameState::Player2Confirm;
                            } else {
                                gameState = GameState::Player1TurnConfirm;
                            }
                            player1Board.hideShips();
                            showRandomResult = false;
                            updateInfoText();
                        }
                        processingClick = false;
                        return;
                    }
                    if (!showRandomResult) {
                        player1Board.handleClick(x, y);
                        updateInfoText();
                    }
                    processingClick = false;
                    return;
                } else if (gameState == GameState::Player2Placement) {
                    if (randomButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        randomPlacement(player2Board);
                        updateInfoText();
                        processingClick = false;
                        return;
                    }
                    if (resetPlacementButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        resetPlacement(player2Board);
                        processingClick = false;
                        return;
                    }
                    if (confirmPlacementButton.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        if (player2Board.isAllShipsPlaced()) {
                            gameState = GameState::Player1TurnConfirm;
                            player2Board.hideShips();
                            showRandomResult = false;
                            updateInfoText();
                        }
                        processingClick = false;
                        return;
                    }
                    if (!showRandomResult) {
                        player2Board.handleClick(x, y);
                        updateInfoText();
                    }
                    processingClick = false;
                    return;
                }
                
                if (gameMode == GameMode::PvP) {
                    if ((gameState == GameState::Player1Turn || gameState == GameState::Player1Hit) && !isWaiting) {
                        if (x >= 520) {
                            if (player2Board.canShoot(x, y, 520)) {
                                player2Board.showShips();
                                bool hit = player2Board.shootAt(x, y, 520);
                                player2Board.hideShips();
                                
                                if (hit) {
                                    if (player2Board.checkWin()) {
                                        gameState = GameState::GameOver;
                                        infoText.setString("PLAYER 1 WINS!");
                                        instructionText.setString("Press R to restart");
                                    } else {
                                        gameState = GameState::Player1Hit;
                                        updateInfoText();
                                    }
                                } else {
                                    waitingPlayer = 1;
                                    gameState = GameState::Player2TurnConfirm;
                                    updateInfoText();
                                }
                            }
                        }
                        processingClick = false;
                        return;
                    } else if ((gameState == GameState::Player2Turn || gameState == GameState::Player2Hit) && !isWaiting) {
                        if (x >= 520) {
                            if (player1Board.canShoot(x, y, 520)) {
                                player1Board.showShips();
                                bool hit = player1Board.shootAt(x, y, 520);
                                player1Board.hideShips();
                                
                                if (hit) {
                                    if (player1Board.checkWin()) {
                                        gameState = GameState::GameOver;
                                        infoText.setString("PLAYER 2 WINS!");
                                        instructionText.setString("Press R to restart");
                                    } else {
                                        gameState = GameState::Player2Hit;
                                        updateInfoText();
                                    }
                                } else {
                                    waitingPlayer = 2;
                                    gameState = GameState::Player1TurnConfirm;
                                    updateInfoText();
                                }
                            }
                        }
                        processingClick = false;
                        return;
                    }
                }
                
                if (gameMode == GameMode::PvE) {
                    if ((gameState == GameState::Player1Turn || gameState == GameState::Player1Hit) && !isWaiting) {
                        if (x >= 520) {
                            if (player2Board.canShoot(x, y, 520)) {
                                player2Board.showShips();
                                bool hit = player2Board.shootAt(x, y, 520);
                                player2Board.hideShips();
                                
                                if (hit) {
                                    if (player2Board.checkWin()) {
                                        gameState = GameState::GameOver;
                                        infoText.setString("PLAYER 1 WINS!");
                                        instructionText.setString("Press R to restart");
                                    } else {
                                        gameState = GameState::Player1Hit;
                                        updateInfoText();
                                    }
                                } else {
                                    gameState = GameState::ComputerTurn;
                                    isWaiting = true;
                                    waitStartTime = std::chrono::steady_clock::now();
                                    waitDuration = 0.3f;
                                    nextStateAfterWait = GameState::ComputerTurn;
                                    updateInfoText();
                                }
                            }
                        }
                        processingClick = false;
                        return;
                    }
                }
                
                processingClick = false;
            }
        }
        
        if (event.type == sf::Event::MouseButtonReleased) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                clickCooldown = false;
                processingClick = false;
            }
        }
    }
}

void Game::update() {
    if (isWaiting) {
        auto now = std::chrono::steady_clock::now();
        float elapsed = std::chrono::duration<float>(now - waitStartTime).count();
        
        if (elapsed >= waitDuration) {
            isWaiting = false;
            if (gameState == GameState::ComputerTurn) {
                computerTurn();
            } else {
                gameState = nextStateAfterWait;
                updateInfoText();
            }
        }
    }
}

void Game::render() {
    window.clear(sf::Color(25, 25, 50));
    
    if (gameState == GameState::MainMenu) {
        window.draw(infoText);
        window.draw(instructionText);
        window.draw(pvpButton);
        window.draw(pvpButtonText);
        window.draw(pveButton);
        window.draw(pveButtonText);
        window.display();
        return;
    }
    
    if (gameState == GameState::Player1Confirm || gameState == GameState::Player2Confirm) {
        window.draw(button);
        window.draw(buttonText);
        window.draw(infoText);
        window.draw(instructionText);
        window.display();
        return;
    }
    
    if (gameState == GameState::Player1TurnConfirm || gameState == GameState::Player2TurnConfirm) {
        window.draw(startBattleButton);
        window.draw(startBattleText);
        window.draw(infoText);
        window.draw(instructionText);
        window.display();
        return;
    }
    
    if (gameState == GameState::Player1Placement) {
        player1Board.draw(window, 50);
        if (!showRandomResult) {
            player1Board.drawPreview(window, mousePos.x, mousePos.y, 50);
        }
        drawShipList(window, player1Board, 470);
        window.draw(randomButton);
        window.draw(randomButtonText);
        window.draw(resetPlacementButton);
        window.draw(resetPlacementText);
        window.draw(confirmPlacementButton);
        window.draw(confirmPlacementText);
    } else if (gameState == GameState::Player2Placement) {
        player2Board.draw(window, 50);
        if (!showRandomResult) {
            player2Board.drawPreview(window, mousePos.x, mousePos.y, 50);
        }
        drawShipList(window, player2Board, 470);
        window.draw(randomButton);
        window.draw(randomButtonText);
        window.draw(resetPlacementButton);
        window.draw(resetPlacementText);
        window.draw(confirmPlacementButton);
        window.draw(confirmPlacementText);
    }
    else if (gameState == GameState::Player1Turn || gameState == GameState::Player1Hit ||
             gameState == GameState::Player2Turn || gameState == GameState::Player2Hit ||
             gameState == GameState::ComputerTurn ||
             gameState == GameState::WaitingForTurn) {
        
        if (gameMode == GameMode::PvP) {
            if (gameState == GameState::Player1Turn || gameState == GameState::Player1Hit || gameState == GameState::WaitingForTurn) {
                player1Board.showShips();
                player1Board.draw(window, 50);
                player2Board.hideShips();
                player2Board.draw(window, 520);
                
                if ((gameState == GameState::Player1Turn || gameState == GameState::Player1Hit) && mousePos.x >= 520) {
                    player2Board.drawShootPreview(window, mousePos.x, mousePos.y, 520);
                }
            } else {
                player2Board.showShips();
                player2Board.draw(window, 50);
                player1Board.hideShips();
                player1Board.draw(window, 520);
                
                if ((gameState == GameState::Player2Turn || gameState == GameState::Player2Hit) && mousePos.x >= 520) {
                    player1Board.drawShootPreview(window, mousePos.x, mousePos.y, 520);
                }
            }
        } else {
            player1Board.showShips();
            player1Board.draw(window, 50);
            player2Board.hideShips();
            player2Board.draw(window, 520);
            
            if ((gameState == GameState::Player1Turn || gameState == GameState::Player1Hit) && mousePos.x >= 520) {
                player2Board.drawShootPreview(window, mousePos.x, mousePos.y, 520);
            }
        }
        
        if (showComputerShot && gameState == GameState::ComputerTurn) {
            sf::CircleShape circle(8);
            circle.setFillColor(sf::Color(255, 50, 50));
            circle.setOutlineThickness(2);
            circle.setOutlineColor(sf::Color(255, 255, 255));
            circle.setPosition(50 + lastComputerShot.y * 40 + 12, 50 + lastComputerShot.x * 40 + 12);
            window.draw(circle);
        }
        
        sf::RectangleShape frame1(sf::Vector2f(410, 410));
        frame1.setPosition(45, 45);
        frame1.setFillColor(sf::Color::Transparent);
        frame1.setOutlineThickness(2);
        frame1.setOutlineColor(sf::Color(100, 100, 200, 100));
        window.draw(frame1);
        
        sf::RectangleShape frame2(sf::Vector2f(410, 410));
        frame2.setPosition(515, 45);
        frame2.setFillColor(sf::Color::Transparent);
        frame2.setOutlineThickness(2);
        frame2.setOutlineColor(sf::Color(100, 100, 200, 100));
        window.draw(frame2);
        
        sf::Text label1, label2;
        label1.setFont(font);
        label1.setCharacterSize(16);
        label1.setFillColor(sf::Color(200, 200, 255));
        label1.setStyle(sf::Text::Bold);
        label1.setPosition(50, 15);
        
        label2.setFont(font);
        label2.setCharacterSize(16);
        label2.setFillColor(sf::Color(200, 200, 255));
        label2.setStyle(sf::Text::Bold);
        label2.setPosition(520, 15);
        
        if (gameMode == GameMode::PvP) {
            if (gameState == GameState::Player1Turn || gameState == GameState::Player1Hit || gameState == GameState::WaitingForTurn) {
                label1.setString("PLAYER 1");
                label2.setString("PLAYER 2");
            } else {
                label1.setString("PLAYER 2");
                label2.setString("PLAYER 1");
            }
        } else {
            label1.setString("YOUR SHIPS");
            label2.setString("COMPUTER");
        }
        
        window.draw(label1);
        window.draw(label2);
    }
    else if (gameState == GameState::GameOver) {
        player1Board.showShips();
        player2Board.showShips();
        player1Board.draw(window, 50);
        player2Board.draw(window, 520);
    }
    
    if (gameState == GameState::Player1Placement || gameState == GameState::Player2Placement) {
        infoText.setPosition(320, 545);
        instructionText.setPosition(280, 585);
        window.draw(infoText);
        window.draw(instructionText);
    } else if (gameState == GameState::Player1Turn || gameState == GameState::Player1Hit ||
               gameState == GameState::Player2Turn || gameState == GameState::Player2Hit ||
               gameState == GameState::ComputerTurn ||
               gameState == GameState::WaitingForTurn) {
        infoText.setPosition(380, 655);
        instructionText.setPosition(340, 695);
        window.draw(infoText);
        window.draw(instructionText);
    } else if (gameState == GameState::GameOver) {
        infoText.setPosition(380, 300);
        instructionText.setPosition(400, 350);
        window.draw(infoText);
        window.draw(instructionText);
    }
    
    window.display();
}