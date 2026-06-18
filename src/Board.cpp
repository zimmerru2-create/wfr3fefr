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
    updateShipsToPlace();
}

void Board::updateShipsToPlace() {
    // Корабли для расстановки: 4, 3, 3, 2, 2, 2, 1, 1, 1, 1
    shipsToPlace = { 4, 3, 3, 2, 2, 2, 1, 1, 1, 1 };
    currentShipIndex = 0;
}

void Board::clearShips() {
    // Очищаем все корабли с поля
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (grid[r][c] == CellState::Ship) {
                grid[r][c] = CellState::Empty;
            }
        }
    }
    updateShipsToPlace();
}

bool Board::isAllShipsPlaced() const {
    return currentShipIndex >= static_cast<int>(shipsToPlace.size());
}

void Board::setPlacementState(PlacementState newState) {
    state = newState;
}

PlacementState Board::getPlacementState() const {
    return state;
}

// НОВЫЕ МЕТОДЫ ДЛЯ ДОСТУПА
int Board::getCurrentShipSize() const {
    if (currentShipIndex < static_cast<int>(shipsToPlace.size())) {
        return shipsToPlace[currentShipIndex];
    }
    return 0;
}

bool Board::getIsHorizontal() const {
    return isHorizontal;
}

void Board::toggleOrientation() {
    isHorizontal = !isHorizontal;
}

int Board::getRemainingShips() const {
    return static_cast<int>(shipsToPlace.size()) - currentShipIndex;
}

sf::Vector2i Board::getCellAt(int x, int y) const {
    int col = (x - OFFSET) / CELL_SIZE;
    int row = (y - OFFSET) / CELL_SIZE;
    return { row, col };
}

bool Board::isValidPlacement(int row, int col, int size, bool horizontal) const {
    // Проверяем выход за границы
    if (horizontal) {
        if (col + size > SIZE) return false;
    }
    else {
        if (row + size > SIZE) return false;
    }

    // Проверяем, что клетки свободны и рядом нет кораблей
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

    // Ставим корабль
    for (int i = 0; i < size; ++i) {
        if (horizontal) {
            grid[row][col + i] = CellState::Ship;
        }
        else {
            grid[row + i][col] = CellState::Ship;
        }
    }

    return true;
}

bool Board::handleClick(int x, int y) {
    auto [row, col] = getCellAt(x, y);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    // Если режим расстановки
    if (state == PlacementState::Placing) {
        // Проверяем, все ли корабли уже расставлены
        if (isAllShipsPlaced()) {
            std::cout << "Все корабли уже расставлены! Нажмите R для перезапуска." << std::endl;
            return false;
        }

        int shipSize = getCurrentShipSize();

        // Пробуем поставить корабль
        if (placeShip(row, col, shipSize, isHorizontal)) {
            std::cout << "Корабль размера " << shipSize << " поставлен!" << std::endl;
            currentShipIndex++;

            // Проверяем, все ли корабли поставлены
            if (isAllShipsPlaced()) {
                std::cout << "Все корабли расставлены! Теперь можно играть!" << std::endl;
                std::cout << "Нажмите R, чтобы начать игру заново." << std::endl;
            }
            else {
                std::cout << "Поставьте корабль размера " << getCurrentShipSize() << std::endl;
                std::cout << "Нажмите ПРОБЕЛ, чтобы повернуть корабль." << std::endl;
            }
            return true;
        }
        else {
            std::cout << "Нельзя поставить корабль здесь! Попробуйте другое место." << std::endl;
            return false;
        }
    }

    // Если режим игры - стреляем
    if (state == PlacementState::Playing) {
        CellState& cell = grid[row][col];

        if (cell == CellState::Ship) {
            cell = CellState::Hit;
            std::cout << "Попадание! (" << row << ", " << col << ")" << std::endl;
            return true;
        }
        else if (cell == CellState::Empty) {
            cell = CellState::Miss;
            std::cout << "Промах! (" << row << ", " << col << ")" << std::endl;
            return true;
        }
    }

    return false;
}

void Board::drawCell(sf::RenderWindow& window, int row, int col) {
    cellShape.setPosition(
        static_cast<float>(OFFSET + col * CELL_SIZE + 1),
        static_cast<float>(OFFSET + row * CELL_SIZE + 1)
    );

    CellState stateCell = grid[row][col];
    switch (stateCell) {
    case CellState::Empty:
        cellShape.setFillColor(sf::Color(200, 200, 255));
        break;
    case CellState::Ship:
        cellShape.setFillColor(sf::Color(100, 100, 200));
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

void Board::draw(sf::RenderWindow& window) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            drawCell(window, row, col);
        }
    }
}