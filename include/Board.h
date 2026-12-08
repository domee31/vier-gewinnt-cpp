#pragma once
#include <vector>

class Board {
private:
    std::vector<std::vector<char>> grid;
    int rows;
    int columns;

public:
    Board(int playerCount);
    int getRows() const;
    int getColumns() const;
    bool isColumnValid(int column) const;
    bool isColumnFull(int column) const;
    bool placeToken(int column, char symbol);
    void display() const;
    bool isFull() const;
};
