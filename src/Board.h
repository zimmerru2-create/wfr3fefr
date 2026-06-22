#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class CellState {
    Empty,
    Ship,
    Hit,
    Miss,
    Sunk,
    Blocked
};

struct ShipInfo {
    int size;
    bool isPlaced;
};

struct ShipSegment {
    int row;
    int col;
    bool isHit;
};

struct Ship {
    std::vector<ShipSegment> segments;
    bool isSunk;
};

class Board {
public:
    Board();
    void reset();
    bool handleClick(int x, int y);
    void draw(sf::RenderWindow& window, int offsetX);
    void drawPreview(sf::RenderWindow& window, int mouseX, int mouseY, int offsetX);
    void drawShootPreview(sf::RenderWindow& window, int mouseX, int mouseY, int offsetX);
    bool isAllShipsPlaced() const;
    void hideShips();
    void showShips();
    bool shootAt(int x, int y, int offsetX);
    bool canShoot(int x, int y, int offsetX) const;

    int getCurrentShipSize() const;
    int getCurrentShipIndex() const;
    bool getIsHorizontal() const;
    void toggleOrientation();
    void setCurrentShipIndex(int index);
    int getRemainingShips() const;
    std::vector<ShipInfo> getShipsList() const;

    sf::Vector2i getCellAt(int x, int y, int offsetX) const;
    bool checkWin() const;
    CellState getCellState(int row, int col) const;

    void setFont(const sf::Font& f);

    // Публичный для randomPlacement
    bool placeShip(int row, int col, int size, bool horizontal);

private:
    static const int SIZE = 10;
    static const int CELL_SIZE = 40;
    static const int OFFSET_Y = 50;

    std::vector<std::vector<CellState>> grid;
    std::vector<Ship> shipsData;
    sf::RectangleShape cellShape;
    sf::Font font;
    bool shipsVisible;

    std::vector<ShipInfo> ships;
    int currentShipIndex;
    bool isHorizontal;

    void drawCell(sf::RenderWindow& window, int row, int col, int offsetX, CellState state, sf::Color color);
    bool isValidPlacement(int row, int col, int size, bool horizontal) const;
    void updateShipsList();
    void checkAndSinkShip(int row, int col);
    void blockAroundShip(int row, int col);
    bool isAdjacentToShip(int row, int col) const;
};