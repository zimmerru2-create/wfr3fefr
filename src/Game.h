#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void update();
    void render();
    void updateInfoText();  // Новый метод для обновления текста

    sf::RenderWindow window;
    Board board;
    bool isRunning;
    sf::Font font;
    sf::Text infoText;
};