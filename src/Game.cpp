#include "Game.h"

Game::Game()
    : window(sf::VideoMode(500, 580), "Sea Battle", sf::Style::Close)  // Вот здесь!
    , isRunning(true) {

    window.setFramerateLimit(60);

    // Загружаем шрифт
    bool fontLoaded = false;
    if (font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        fontLoaded = true;
    }
    else if (font.loadFromFile("arial.ttf")) {
        fontLoaded = true;
    }

    infoText.setFont(font);
    infoText.setCharacterSize(16);
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition(10, 470);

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
    if (board.getPlacementState() == PlacementState::Placing) {
        if (!board.isAllShipsPlaced()) {
            text = "=== SHIP PLACEMENT ===\n";
            text += "Size: " + std::to_string(board.getCurrentShipSize()) + "\n";
            text += "Direction: " + std::string(board.getIsHorizontal() ? "H" : "V") + "\n";
            text += "Left: " + std::to_string(board.getRemainingShips()) + "\n";
            text += "SPACE to rotate";
        }
        else {
            text = "All ships placed!\n";
            text += "Press R to restart";
        }
    }
    infoText.setString(text);
}

void Game::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
            isRunning = false;
        }

        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                if (board.getPlacementState() == PlacementState::Placing) {
                    board.toggleOrientation();
                    updateInfoText();
                }
            }

            if (event.key.code == sf::Keyboard::R) {
                board.reset();
                board.setPlacementState(PlacementState::Placing);
                updateInfoText();
            }
        }

        if (event.type == sf::Event::MouseButtonPressed) {
            if (event.mouseButton.button == sf::Mouse::Left) {
                board.handleClick(event.mouseButton.x, event.mouseButton.y);
                updateInfoText();
            }
        }
    }
}

void Game::update() {
    // Пусто
}

void Game::render() {
    window.clear(sf::Color(50, 50, 80));
    board.draw(window);
    window.draw(infoText);
    window.display();
}