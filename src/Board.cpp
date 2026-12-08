#include "Board.h"
#include <iostream>

Board::Board(int playerCount) {
    int extra = (playerCount - 2) * 2;
    columns = 7 + extra;
    rows = 6 + extra;
    grid = std::vector<std::vector<char>>(rows, std::vector<char>(columns, '.'));
}

int Board::getRows() const {
    return rows;
}

int Board::getColumns() const {
    return columns;
}

bool Board::isColumnValid(int column) const {
    return column >= 0 && column < columns;
}

bool Board::isColumnFull(int column) const {
    return grid[0][column] != '.';
}

bool Board::placeToken(int column, char symbol) {
    if (!isColumnValid(column)) {
        return false;
    }
    if (isColumnFull(column)) {
        return false;
    }
    for (int row = rows - 1; row >= 0; row--) {
        if (grid[row][column] == '.') {
            grid[row][column] = symbol;
            return true;
        }
    }
    return false;
}

void Board::display() const {
    std::cout << "\n ";
    for (int c = 1; c <= columns; c++) {
        std::cout << c << (c < 10 ? "  " : " ");
    }
    std::cout << "\n";
    for (int r = 0; r < rows; r++) {
        std::cout << " ";
        for (int c = 0; c < columns; c++) {
            std::cout << grid[r][c] << "  ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

bool Board::isFull() const {
    for (int c = 0; c < columns; c++) {
        if (!isColumnFull(c)) {
            return false;
        }
    }
    return true;
}
