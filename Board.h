#ifndef BOARD_H
#define BOARD_H

#include <vector>
#include "Tile.h"

class Board {
public:
    Board(int rows, int cols, int mines);

    void printBoard(bool hideMines) const;

    void flagToggle(int r, int c);
    int reveal(int r, int c);
    bool checkWin() const;
    void revealAllMines();

private:
    int rows_;
    int cols_;
    int mines_;
    int tilesRevealed_;

    std::vector<std::vector<Tile>> grid_;

    void placeMines();
    void calculateAdjacentMines();
    bool inBounds(int r, int c) const;
    void revealZeros(int r, int c);
};

#endif
