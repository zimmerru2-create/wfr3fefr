#include "Board.h"
#include <iostream>

Board::Board() {
    cellShape.setSize(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
    cellShape.setOutlineThickness(1);
    cellShape.setOutlineColor(sf::Color::Black);
    state = PlacementState::Placing;
    isHorizontal = true;
    reset();
}

void Board::reset() {
    grid.assign(SIZE, std::vector<CellState>(SIZE, CellState::Empty));
    state = PlacementState::Placing;
    isHorizontal = true;
    currentShipIndex = 0;
    updateShipsList();
}

void Board::updateShipsList() {
    ships = {
        {4, false, sf::Color(200, 100, 100)},
        {3, false, sf::Color(100, 200, 100)},
        {3, false, sf::Color(100, 200, 100)},
        {2, false, sf::Color(100, 100, 200)},
        {2, false, sf::Color(100, 100, 200)},
        {2, false, sf::Color(100, 100, 200)},
        {1, false, sf::Color(200, 200, 100)},
        {1, false, sf::Color(200, 200, 100)},
        {1, false, sf::Color(200, 200, 100)},
        {1, false, sf::Color(200, 200, 100)}
    };
    currentShipIndex = 0;
}

void Board::setCurrentShipIndex(int index) {
    if (index >= 0 && index < ships.size() && !ships[index].isPlaced) {
        currentShipIndex = index;
    }
}

std::vector<ShipInfo> Board::getShipsList() const {
    return ships;
}

void Board::clearShips() {
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (grid[r][c] == CellState::Ship) {
                grid[r][c] = CellState::Empty;
            }
        }
    }
    updateShipsList();
}

bool Board::isAllShipsPlaced() const {
    for (const auto& ship : ships) {
        if (!ship.isPlaced) return false;
    }
    return true;
}

void Board::setPlacementState(PlacementState newState) {
    state = newState;
}

PlacementState Board::getPlacementState() const {
    return state;
}

int Board::getCurrentShipSize() const {
    if (currentShipIndex < ships.size()) {
        return ships[currentShipIndex].size;
    }
    return 0;
}
int Board::getCurrentShipIndex() const {
    return currentShipIndex;
}

bool Board::getIsHorizontal() const {
    return isHorizontal;
}

void Board::toggleOrientation() {
    isHorizontal = !isHorizontal;
}

int Board::getRemainingShips() const {
    int remaining = 0;
    for (const auto& ship : ships) {
        if (!ship.isPlaced) remaining++;
    }
    return remaining;
}

sf::Vector2i Board::getCellAt(int x, int y) const {
    int col = (x - OFFSET_X) / CELL_SIZE;
    int row = (y - OFFSET_Y) / CELL_SIZE;
    return { row, col };
}

bool Board::isValidPlacement(int row, int col, int size, bool horizontal) const {
    if (horizontal) {
        if (col + size > SIZE) return false;
    }
    else {
        if (row + size > SIZE) return false;
    }

    for (int r = row - 1; r <= row + (horizontal ? 0 : size - 1) + 1; ++r) {
        for (int c = col - 1; c <= col + (horizontal ? size - 1 : 0) + 1; ++c) {
            if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (grid[r][c] == CellState::Ship) {
                    return false;
                }
            }
        }
    }
    return true;
}

bool Board::placeShip(int row, int col, int size, bool horizontal) {
    if (!isValidPlacement(row, col, size, horizontal)) {
        return false;
    }

    for (int i = 0; i < size; ++i) {
        if (horizontal) {
            grid[row][col + i] = CellState::Ship;
        }
        else {
            grid[row + i][col] = CellState::Ship;
        }
    }

    ships[currentShipIndex].isPlaced = true;

    // Находим следующий неразмещенный корабль
    for (int i = 0; i < ships.size(); ++i) {
        if (!ships[i].isPlaced) {
            currentShipIndex = i;
            return true;
        }
    }

    return true;
}

bool Board::handleClick(int x, int y) {
    auto [row, col] = getCellAt(x, y);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    if (state == PlacementState::Placing) {
        if (isAllShipsPlaced()) {
            return false;
        }

        int shipSize = getCurrentShipSize();

        if (placeShip(row, col, shipSize, isHorizontal)) {
            return true;
        }
        else {
            return false;
        }
    }

    if (state == PlacementState::Playing) {
        CellState& cell = grid[row][col];

        if (cell == CellState::Ship) {
            cell = CellState::Hit;
            return true;
        }
        else if (cell == CellState::Empty) {
            cell = CellState::Miss;
            return true;
        }
    }

    return false;
}

void Board::drawCell(sf::RenderWindow& window, int row, int col, CellState state, sf::Color color) {
    cellShape.setPosition(
        static_cast<float>(OFFSET_X + col * CELL_SIZE + 1),
        static_cast<float>(OFFSET_Y + row * CELL_SIZE + 1)
    );

    switch (state) {
    case CellState::Empty:
        cellShape.setFillColor(sf::Color(200, 200, 255));
        break;
    case CellState::Ship:
        cellShape.setFillColor(color);
        break;
    case CellState::Hit:
        cellShape.setFillColor(sf::Color::Red);
        break;
    case CellState::Miss:
        cellShape.setFillColor(sf::Color(150, 150, 150));
        break;
    }
    window.draw(cellShape);
}

void Board::drawPreview(sf::RenderWindow& window, int mouseX, int mouseY) {
    if (state != PlacementState::Placing || isAllShipsPlaced()) {
        return;
    }

    auto [row, col] = getCellAt(mouseX, mouseY);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return;
    }

    int size = getCurrentShipSize();
    bool valid = isValidPlacement(row, col, size, isHorizontal);
    sf::Color color = valid ? sf::Color(100, 255, 100, 150) : sf::Color(255, 100, 100, 150);

    for (int i = 0; i < size; ++i) {
        int r = row + (isHorizontal ? 0 : i);
        int c = col + (isHorizontal ? i : 0);

        if (r < SIZE && c < SIZE) {
            cellShape.setPosition(
                static_cast<float>(OFFSET_X + c * CELL_SIZE + 1),
                static_cast<float>(OFFSET_Y + r * CELL_SIZE + 1)
            );
            cellShape.setFillColor(color);
            window.draw(cellShape);
        }
    }
}

void Board::draw(sf::RenderWindow& window) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            CellState state = grid[row][col];
            sf::Color color = sf::Color(100, 100, 200);

            // Проверяем, есть ли корабль в этой клетке
            if (state == CellState::Ship) {
                color = sf::Color(100, 100, 200);
                drawCell(window, row, col, state, color);
            }
            else {
                drawCell(window, row, col, state, sf::Color::White);
            }
        }
    }
}