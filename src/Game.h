#pragma once
#include <SFML/Graphics.hpp>
#include "Board.h"
#include <vector>

class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void update();
    void render();
    void updateInfoText();
    void drawShipList(sf::RenderWindow& window);

    sf::RenderWindow window;
    Board board;
    bool isRunning;
    sf::Font font;
    sf::Text infoText;
    sf::Text shipListText;
    sf::RectangleShape shipButton;
    int selectedShipIndex;
    bool showPreview;
    sf::Vector2i mousePos;
};