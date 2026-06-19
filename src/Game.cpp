#include "Game.h"
#include <sstream>

Game::Game()
    : window(sf::VideoMode(700, 580), "Sea Battle - Ship Placement", sf::Style::Close)
    , isRunning(true)
    , selectedShipIndex(0)
    , showPreview(false) {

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
    infoText.setCharacterSize(14);
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition(460, 10);

    shipListText.setFont(font);
    shipListText.setCharacterSize(14);
    shipListText.setFillColor(sf::Color::White);
    shipListText.setPosition(460, 100);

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
            text = "SIZE: " + std::to_string(board.getCurrentShipSize()) + "\n";
            text += "DIR: " + std::string(board.getIsHorizontal() ? "H" : "V") + "\n";
            text += "LEFT: " + std::to_string(board.getRemainingShips()) + "\n";
            text += "SPACE - rotate";
        }
        else {
            text = "ALL PLACED!\nR - restart";
        }
    }
    infoText.setString(text);
}

void Game::drawShipList(sf::RenderWindow& window) {
    auto ships = board.getShipsList();
    float y = 100.0f;
    int visibleIndex = 0;  // Счётчик видимых кораблей

    for (int i = 0; i < static_cast<int>(ships.size()); ++i) {
        // Пропускаем уже поставленные корабли
        if (ships[i].isPlaced) {
            continue;
        }

        sf::RectangleShape shipRect;
        shipRect.setSize(sf::Vector2f(30.0f + static_cast<float>(ships[i].size) * 15.0f, 20.0f));
        shipRect.setPosition(460.0f, y);

        // Подсвечиваем выбранный корабль
        if (i == board.getCurrentShipIndex()) {
            shipRect.setFillColor(sf::Color(255, 200, 100));  // Жёлтый
        }
        else {
            shipRect.setFillColor(sf::Color(150, 150, 200));  // Синий
        }

        shipRect.setOutlineThickness(1.0f);
        shipRect.setOutlineColor(sf::Color::White);
        window.draw(shipRect);

        // Рисуем размер корабля
        sf::Text sizeText;
        sizeText.setFont(font);
        sizeText.setCharacterSize(12);
        sizeText.setFillColor(sf::Color::White);
        sizeText.setPosition(465.0f, y + 2.0f);
        sizeText.setString(std::to_string(ships[i].size));
        window.draw(sizeText);

        y += 25.0f;
        visibleIndex++;
    }

    // Если все корабли поставлены, показываем сообщение
    if (visibleIndex == 0) {
        sf::Text emptyText;
        emptyText.setFont(font);
        emptyText.setCharacterSize(14);
        emptyText.setFillColor(sf::Color::Green);
        emptyText.setPosition(460, 100);
        emptyText.setString("All ships placed!\nPress R to restart");
        window.draw(emptyText);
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
                int x = event.mouseButton.x;
                int y = event.mouseButton.y;

                // Проверяем клик по списку кораблей (справа)
                if (x >= 460) {
                    auto ships = board.getShipsList();
                    float listY = 100.0f;
                    for (int i = 0; i < static_cast<int>(ships.size()); ++i) {
                        // Пропускаем уже поставленные корабли
                        if (ships[i].isPlaced) {
                            continue;
                        }
                        if (y >= static_cast<int>(listY) && y <= static_cast<int>(listY + 20.0f)) {
                            board.setCurrentShipIndex(i);
                            updateInfoText();
                            break;
                        }
                        listY += 25.0f;
                    }
                }
                else {
                    // Клик по доске
                    board.handleClick(x, y);
                    updateInfoText();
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

    // Рисуем доску
    board.draw(window);

    // Рисуем предпросмотр
    if (showPreview && board.getPlacementState() == PlacementState::Placing) {
        board.drawPreview(window, mousePos.x, mousePos.y);
    }

    // Рисуем список кораблей
    drawShipList(window);

    // Рисуем текст
    window.draw(infoText);

    window.display();
}