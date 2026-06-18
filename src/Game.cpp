#include "Game.h"
#include <iostream>

Game::Game()
    : window(sf::VideoMode(500, 550), "Морской бой - Расстановка")
    , isRunning(true) {

    window.setFramerateLimit(60);

    // Пытаемся загрузить шрифт
    if (!font.loadFromFile("arial.ttf")) {
        // Если шрифта нет - создаём текст без шрифта
    }

    infoText.setFont(font);
    infoText.setCharacterSize(18);
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition(10, 10);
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
            text = "Расстановка кораблей\n";
            text += "Корабль размера: " + std::to_string(board.getCurrentShipSize()) + "\n";
            text += "Ориентация: " + std::string(board.getIsHorizontal() ? "Горизонталь" : "Вертикаль") + "\n";
            text += "Осталось: " + std::to_string(board.getRemainingShips()) + " кораблей\n";
            text += "Нажмите ПРОБЕЛ для поворота";
        }
        else {
            text = "Все корабли расставлены!\n";
            text += "Нажмите R, чтобы начать заново";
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
            // Пробел - поворот корабля
            if (event.key.code == sf::Keyboard::Space) {
                if (board.getPlacementState() == PlacementState::Placing) {
                    board.toggleOrientation();
                    std::cout << "Ориентация: " << (board.getIsHorizontal() ? "Горизонталь" : "Вертикаль") << std::endl;
                    updateInfoText();
                }
            }

            // R - сброс игры
            if (event.key.code == sf::Keyboard::R) {
                board.reset();
                board.setPlacementState(PlacementState::Placing);
                updateInfoText();
                std::cout << "Игра сброшена! Начните расстановку заново." << std::endl;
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
    // Обновляем текст при изменении состояния
}

void Game::render() {
    window.clear(sf::Color(50, 50, 80));
    board.draw(window);
    window.draw(infoText);
    window.display();
}