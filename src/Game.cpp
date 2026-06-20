#include "Game.h"

Game::Game()
    : window(sf::VideoMode(900, 600), "Sea Battle", sf::Style::Close)
    , gameState(GameState::Player1Confirm)
    , isRunning(true)
    , showPreview(false) {

    window.setFramerateLimit(60);

    if (font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        // Шрифт загружен
    }
    else if (font.loadFromFile("arial.ttf")) {
        // Шрифт загружен из папки
    }

    infoText.setFont(font);
    infoText.setCharacterSize(28);
    infoText.setFillColor(sf::Color::Yellow);
    infoText.setPosition(250, 150);

    instructionText.setFont(font);
    instructionText.setCharacterSize(18);
    instructionText.setFillColor(sf::Color::White);
    instructionText.setPosition(200, 250);

    button.setSize(sf::Vector2f(200, 60));
    button.setPosition(350, 350);
    button.setFillColor(sf::Color(0, 150, 0));
    button.setOutlineThickness(2);
    button.setOutlineColor(sf::Color::White);

    buttonText.setFont(font);
    buttonText.setCharacterSize(22);
    buttonText.setFillColor(sf::Color::White);
    buttonText.setPosition(380, 370);
    buttonText.setString("I AM PLAYER 1");

    resetGame();
}

void Game::resetGame() {
    player1Board.reset();
    player2Board.reset();
    gameState = GameState::Player1Confirm;
    player1Board.showShips();
    player2Board.showShips();
    updateInfoText();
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
    case GameState::Player1Confirm:
        text = "PLAYER 1";
        instruction = "Press the button when you are ready";
        buttonLabel = "I AM PLAYER 1";
        break;

    case GameState::Player1Placement:
        text = "PLAYER 1 - Place your ships";
        instruction = "Click to place | SPACE to rotate | R to restart";
        buttonLabel = "";
        break;

    case GameState::Player2Confirm:
        text = "PLAYER 2";
        instruction = "Press the button when you are ready";
        buttonLabel = "I AM PLAYER 2";
        break;

    case GameState::Player2Placement:
        text = "PLAYER 2 - Place your ships";
        instruction = "Click to place | SPACE to rotate | R to restart";
        buttonLabel = "";
        break;

    case GameState::Player1TurnConfirm:
        text = "PLAYER 1 - Your turn!";
        instruction = "Press the button to start shooting";
        buttonLabel = "START BATTLE!";
        break;

    case GameState::Player1Turn:
        text = "PLAYER 1 - Your turn!";
        instruction = "Click on enemy board to shoot";
        buttonLabel = "";
        break;

    case GameState::Player2TurnConfirm:
        text = "PLAYER 2 - Your turn!";
        instruction = "Press the button to start shooting";
        buttonLabel = "START BATTLE!";
        break;

    case GameState::Player2Turn:
        text = "PLAYER 2 - Your turn!";
        instruction = "Click on enemy board to shoot";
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
    float y = 80.0f;

    for (int i = 0; i < static_cast<int>(ships.size()); ++i) {
        if (ships[i].isPlaced) {
            continue;
        }

        sf::RectangleShape shipRect;
        shipRect.setSize(sf::Vector2f(30.0f + static_cast<float>(ships[i].size) * 15.0f, 20.0f));
        shipRect.setPosition(static_cast<float>(offsetX + 5), y);

        if (i == board.getCurrentShipIndex()) {
            shipRect.setFillColor(sf::Color(255, 200, 100));
        }
        else {
            shipRect.setFillColor(sf::Color(150, 150, 200));
        }

        shipRect.setOutlineThickness(1.0f);
        shipRect.setOutlineColor(sf::Color::White);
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

            if (gameState == GameState::Player1Confirm ||
                gameState == GameState::Player2Confirm ||
                gameState == GameState::Player1TurnConfirm ||
                gameState == GameState::Player2TurnConfirm) {

                if (button.getGlobalBounds().contains(static_cast<float>(mousePos.x), static_cast<float>(mousePos.y))) {
                    button.setFillColor(sf::Color(0, 200, 0));
                }
                else {
                    button.setFillColor(sf::Color(0, 150, 0));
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
                }
                else if (gameState == GameState::Player2Placement) {
                    player2Board.toggleOrientation();
                }
                updateInfoText();
            }
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                int x = event.mouseButton.x;
                int y = event.mouseButton.y;

                if (gameState == GameState::Player1Confirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player1Placement;
                        updateInfoText();
                    }
                }
                else if (gameState == GameState::Player2Confirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player2Placement;
                        updateInfoText();
                    }
                }
                else if (gameState == GameState::Player1TurnConfirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player1Turn;
                        updateInfoText();
                    }
                }
                else if (gameState == GameState::Player2TurnConfirm) {
                    if (button.getGlobalBounds().contains(static_cast<float>(x), static_cast<float>(y))) {
                        gameState = GameState::Player2Turn;
                        updateInfoText();
                    }
                }

                // Расстановка кораблей
                else if (gameState == GameState::Player1Placement) {
                    bool result = player1Board.handleClick(x, y);
                    if (result) {
                        updateInfoText();
                        if (player1Board.isAllShipsPlaced()) {
                            gameState = GameState::Player2Confirm;
                            player1Board.hideShips();
                            updateInfoText();
                        }
                    }
                }
                else if (gameState == GameState::Player2Placement) {
                    bool result = player2Board.handleClick(x, y);
                    if (result) {
                        updateInfoText();
                        if (player2Board.isAllShipsPlaced()) {
                            gameState = GameState::Player1TurnConfirm;
                            player2Board.hideShips();
                            updateInfoText();
                        }
                    }
                }

                // Игра
                else if (gameState == GameState::Player1Turn) {
                    bool result = player2Board.handleClick(x, y);
                    if (result) {
                        updateInfoText();
                        if (player2Board.checkWin()) {
                            gameState = GameState::GameOver;
                            infoText.setString("PLAYER 1 WINS!");
                            instructionText.setString("Press R to restart");
                        }
                        else {
                            gameState = GameState::Player2TurnConfirm;
                            updateInfoText();
                        }
                    }
                }
                else if (gameState == GameState::Player2Turn) {
                    bool result = player1Board.handleClick(x, y);
                    if (result) {
                        updateInfoText();
                        if (player1Board.checkWin()) {
                            gameState = GameState::GameOver;
                            infoText.setString("PLAYER 2 WINS!");
                            instructionText.setString("Press R to restart");
                        }
                        else {
                            gameState = GameState::Player1TurnConfirm;
                            updateInfoText();
                        }
                    }
                }
            }
        }
    }
}

void Game::update() {
    // Пусто
}

void Game::render() {
    window.clear(sf::Color(50, 50, 80));

    if (gameState == GameState::Player1Placement) {
        player1Board.draw(window, 50);
        player1Board.drawPreview(window, mousePos.x, mousePos.y, 50);
        drawShipList(window, player1Board, 470);
    }
    else if (gameState == GameState::Player2Placement) {
        player2Board.draw(window, 50);
        player2Board.drawPreview(window, mousePos.x, mousePos.y, 50);
        drawShipList(window, player2Board, 470);
    }
    else if (gameState == GameState::Player1Turn || gameState == GameState::Player1TurnConfirm) {
        player1Board.draw(window, 50);
        player2Board.draw(window, 470);
    }
    else if (gameState == GameState::Player2Turn || gameState == GameState::Player2TurnConfirm) {
        player1Board.draw(window, 50);
        player2Board.draw(window, 470);
    }
    else if (gameState == GameState::GameOver) {
        player1Board.draw(window, 50);
        player2Board.draw(window, 470);
    }

    if (gameState == GameState::Player1Confirm ||
        gameState == GameState::Player2Confirm ||
        gameState == GameState::Player1TurnConfirm ||
        gameState == GameState::Player2TurnConfirm) {
        window.draw(button);
        window.draw(buttonText);
    }

    window.draw(infoText);
    window.draw(instructionText);

    window.display();
}