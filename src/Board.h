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
    Placing,     // идёт расстановка
    Playing      // игра
};

class Board {
public:
    Board();
    void reset();
    bool handleClick(int x, int y);
    void draw(sf::RenderWindow& window);
    bool isAllShipsPlaced() const;
    void setPlacementState(PlacementState state);
    PlacementState getPlacementState() const;
    void clearShips();

    // Новые публичные методы для доступа из Game
    int getCurrentShipSize() const;
    bool getIsHorizontal() const;
    void toggleOrientation();
    int getRemainingShips() const;

private:
    static const int SIZE = 10;
    static const int CELL_SIZE = 40;
    static const int OFFSET = 50;

    std::vector<std::vector<CellState>> grid;
    sf::RectangleShape cellShape;
    PlacementState state;

    // Данные для расстановки
    std::vector<int> shipsToPlace;  // размеры кораблей, которые нужно поставить
    int currentShipIndex;           // индекс текущего корабля
    bool isHorizontal;             // текущая ориентация (горизонталь/вертикаль)

    sf::Vector2i getCellAt(int x, int y) const;
    void drawCell(sf::RenderWindow& window, int row, int col);
    bool isValidPlacement(int row, int col, int size, bool horizontal) const;
    bool placeShip(int row, int col, int size, bool horizontal);
    void updateShipsToPlace();     // обновляет список кораблей для расстановки
};