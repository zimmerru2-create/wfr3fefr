#include "Board.h"

Board::Board() {
    cellShape.setSize(sf::Vector2f(CELL_SIZE - 2, CELL_SIZE - 2));
    cellShape.setOutlineThickness(1);
    cellShape.setOutlineColor(sf::Color::Black);
    isHorizontal = true;
    shipsVisible = true;
    reset();
}

void Board::reset() {
    grid.assign(SIZE, std::vector<CellState>(SIZE, CellState::Empty));
    shipsData.clear();
    isHorizontal = true;
    shipsVisible = true;
    currentShipIndex = 0;
    updateShipsList();
}

void Board::updateShipsList() {
    ships = {
        {4, false}, {3, false}, {3, false},
        {2, false}, {2, false}, {2, false},
        {1, false}, {1, false}, {1, false}, {1, false}
    };
    currentShipIndex = 0;
    shipsData.clear();
}

void Board::setFont(const sf::Font& f) {
    font = f;
}

void Board::setCurrentShipIndex(int index) {
    if (index >= 0 && index < static_cast<int>(ships.size()) && !ships[index].isPlaced) {
        currentShipIndex = index;
    }
}

std::vector<ShipInfo> Board::getShipsList() const {
    return ships;
}

bool Board::isAllShipsPlaced() const {
    for (const auto& ship : ships) {
        if (!ship.isPlaced) return false;
    }
    return true;
}

int Board::getCurrentShipSize() const {
    if (currentShipIndex < static_cast<int>(ships.size())) {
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

void Board::hideShips() {
    shipsVisible = false;
}

void Board::showShips() {
    shipsVisible = true;
}

sf::Vector2i Board::getCellAt(int x, int y, int offsetX) const {
    int col = (x - offsetX) / CELL_SIZE;
    int row = (y - OFFSET_Y) / CELL_SIZE;
    return { row, col };
}

CellState Board::getCellState(int row, int col) const {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE) {
        return grid[row][col];
    }
    return CellState::Empty;
}

bool Board::canShoot(int x, int y, int offsetX) const {
    auto [row, col] = getCellAt(x, y, offsetX);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    CellState state = grid[row][col];

    // Можно стрелять только в пустые клетки или клетки с кораблями
    return (state == CellState::Empty || state == CellState::Ship);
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

    Ship newShip;
    newShip.isSunk = false;

    for (int i = 0; i < size; ++i) {
        int r = row + (horizontal ? 0 : i);
        int c = col + (horizontal ? i : 0);
        grid[r][c] = CellState::Ship;

        ShipSegment seg;
        seg.row = r;
        seg.col = c;
        seg.isHit = false;
        newShip.segments.push_back(seg);
    }

    shipsData.push_back(newShip);
    ships[currentShipIndex].isPlaced = true;

    for (int i = 0; i < static_cast<int>(ships.size()); ++i) {
        if (!ships[i].isPlaced) {
            currentShipIndex = i;
            return true;
        }
    }

    return true;
}

bool Board::isAdjacentToShip(int row, int col) const {
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            int r = row + dr;
            int c = col + dc;
            if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (grid[r][c] == CellState::Ship || grid[r][c] == CellState::Hit) {
                    return true;
                }
            }
        }
    }
    return false;
}

void Board::blockAroundShip(int row, int col) {
    for (int dr = -1; dr <= 1; ++dr) {
        for (int dc = -1; dc <= 1; ++dc) {
            int r = row + dr;
            int c = col + dc;
            if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                if (grid[r][c] == CellState::Empty) {
                    grid[r][c] = CellState::Blocked;
                }
            }
        }
    }
}

void Board::checkAndSinkShip(int row, int col) {
    for (auto& ship : shipsData) {
        for (auto& seg : ship.segments) {
            if (seg.row == row && seg.col == col) {
                seg.isHit = true;

                bool allHit = true;
                for (const auto& s : ship.segments) {
                    if (!s.isHit) {
                        allHit = false;
                        break;
                    }
                }

                if (allHit) {
                    ship.isSunk = true;
                    for (const auto& s : ship.segments) {
                        grid[s.row][s.col] = CellState::Sunk;
                        blockAroundShip(s.row, s.col);
                    }
                }
                return;
            }
        }
    }
}

bool Board::handleClick(int x, int y) {
    int offsetX = 50;
    auto [row, col] = getCellAt(x, y, offsetX);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    if (!isAllShipsPlaced()) {
        int shipSize = getCurrentShipSize();
        if (placeShip(row, col, shipSize, isHorizontal)) {
            return true;
        }
        return false;
    }

    return false;
}

bool Board::shootAt(int x, int y, int offsetX) {
    auto [row, col] = getCellAt(x, y, offsetX);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return false;
    }

    CellState& cell = grid[row][col];

    if (cell == CellState::Hit || cell == CellState::Miss ||
        cell == CellState::Sunk || cell == CellState::Blocked) {
        return false;
    }

    if (cell == CellState::Ship) {
        cell = CellState::Hit;
        checkAndSinkShip(row, col);
        return true;
    }
    else {
        cell = CellState::Miss;
        return false;
    }
}

void Board::drawCell(sf::RenderWindow& window, int row, int col, int offsetX, CellState state, sf::Color color) {
    cellShape.setPosition(
        static_cast<float>(offsetX + col * CELL_SIZE + 1),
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
        cellShape.setFillColor(sf::Color(200, 200, 255));
        break;
    case CellState::Miss:
        cellShape.setFillColor(sf::Color(150, 150, 150));
        break;
    case CellState::Sunk:
        cellShape.setFillColor(sf::Color(200, 50, 50));
        break;
    case CellState::Blocked:
        cellShape.setFillColor(sf::Color(80, 80, 80));
        break;
    }
    window.draw(cellShape);

    // Буква X для Hit (красная)
    if (state == CellState::Hit) {
        sf::Text xText;
        xText.setFont(font);
        xText.setString("X");
        xText.setCharacterSize(26);
        xText.setFillColor(sf::Color::Red);
        xText.setStyle(sf::Text::Bold);

        float centerX = static_cast<float>(offsetX + col * CELL_SIZE + CELL_SIZE / 2);
        float centerY = static_cast<float>(OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2);
        sf::FloatRect textBounds = xText.getLocalBounds();
        xText.setPosition(
            centerX - textBounds.width / 2,
            centerY - textBounds.height / 2 - 2
        );
        window.draw(xText);
    }

    // Буква X для Sunk (чёрная)
    if (state == CellState::Sunk) {
        sf::Text xText;
        xText.setFont(font);
        xText.setString("X");
        xText.setCharacterSize(26);
        xText.setFillColor(sf::Color::Black);
        xText.setStyle(sf::Text::Bold);

        float centerX = static_cast<float>(offsetX + col * CELL_SIZE + CELL_SIZE / 2);
        float centerY = static_cast<float>(OFFSET_Y + row * CELL_SIZE + CELL_SIZE / 2);
        sf::FloatRect textBounds = xText.getLocalBounds();
        xText.setPosition(
            centerX - textBounds.width / 2,
            centerY - textBounds.height / 2 - 2
        );
        window.draw(xText);
    }
}

void Board::drawPreview(sf::RenderWindow& window, int mouseX, int mouseY, int offsetX) {
    if (isAllShipsPlaced()) {
        return;
    }

    auto [row, col] = getCellAt(mouseX, mouseY, offsetX);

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
                static_cast<float>(offsetX + c * CELL_SIZE + 1),
                static_cast<float>(OFFSET_Y + r * CELL_SIZE + 1)
            );
            cellShape.setFillColor(color);
            window.draw(cellShape);
        }
    }
}

void Board::drawShootPreview(sf::RenderWindow& window, int mouseX, int mouseY, int offsetX) {
    auto [row, col] = getCellAt(mouseX, mouseY, offsetX);

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        return;
    }

    CellState state = grid[row][col];

    if (state == CellState::Hit || state == CellState::Miss ||
        state == CellState::Sunk || state == CellState::Blocked) {
        return;
    }

    cellShape.setPosition(
        static_cast<float>(offsetX + col * CELL_SIZE + 1),
        static_cast<float>(OFFSET_Y + row * CELL_SIZE + 1)
    );
    cellShape.setFillColor(sf::Color(100, 255, 100, 128));
    window.draw(cellShape);
}

void Board::draw(sf::RenderWindow& window, int offsetX) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            CellState state = grid[row][col];
            sf::Color color = sf::Color(100, 100, 200);

            if (state == CellState::Ship && !shipsVisible) {
                drawCell(window, row, col, offsetX, CellState::Empty, sf::Color::White);
            }
            else {
                drawCell(window, row, col, offsetX, state, color);
            }
        }
    }
}

bool Board::checkWin() const {
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (grid[r][c] == CellState::Ship) {
                return false;
            }
        }
    }
    return true;
}