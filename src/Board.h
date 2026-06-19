#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class CellState {
    Empty,
    Ship,
    Hit,
    Miss
};

enum class PlacementState {
    Placing,
    Playing
};

struct ShipInfo {
    int size;
    bool isPlaced;
    sf::Color color;
};

class Board {
public:
    Board();
    void reset();
    bool handleClick(int x, int y);
    void draw(sf::RenderWindow& window);
    void drawPreview(sf::RenderWindow& window, int mouseX, int mouseY);
    bool isAllShipsPlaced() const;
    void setPlacementState(PlacementState state);
    PlacementState getPlacementState() const;
    void clearShips();

    int getCurrentShipSize() const;
    int getCurrentShipIndex() const;  // НОВЫЙ МЕТОД
    bool getIsHorizontal() const;
    void toggleOrientation();
    void setCurrentShipIndex(int index);
    int getRemainingShips() const;
    std::vector<ShipInfo> getShipsList() const;

    sf::Vector2i getCellAt(int x, int y) const;

private:
    static const int SIZE = 10;
    static const int CELL_SIZE = 40;
    static const int OFFSET_X = 50;
    static const int OFFSET_Y = 50;

    std::vector<std::vector<CellState>> grid;
    sf::RectangleShape cellShape;
    PlacementState state;

    std::vector<ShipInfo> ships;
    int currentShipIndex;
    bool isHorizontal;

    void drawCell(sf::RenderWindow& window, int row, int col, CellState state, sf::Color color);
    bool isValidPlacement(int row, int col, int size, bool horizontal) const;
    bool placeShip(int row, int col, int size, bool horizontal);
    void updateShipsList();
};