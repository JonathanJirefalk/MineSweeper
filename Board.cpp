#include "Board.h"
#include <iostream>
#include <random>

using namespace std;

Board::Board(int rows, int cols, int mines)
    : rows_(rows), cols_(cols), mines_(mines), tilesRevealed_(0)
{
    grid_.resize(rows_, vector<Tile>(cols_));
    placeMines();
    calculateAdjacentMines();
}


void Board::printBoard(bool hideMines) const {
    cout << "\n    ";
    for (int c = 0; c < cols_; c++) cout << (c + 1) << " ";
    cout << "\n";

    for (int r = 0; r < rows_; r++) {
        char label = 'a' + r;
        cout << label << ":  ";
        for (int c = 0; c < cols_; c++) {
            grid_[r][c].print(hideMines);
        }
        cout << "\n";
    }
}


void Board::flagToggle(int r, int c) {
    if (!grid_[r][c].isRevealed())
        grid_[r][c].toggleFlag();
}


int Board::reveal(int r, int c) {
    if (grid_[r][c].isFlagged() || grid_[r][c].isRevealed())
        return 0;

    grid_[r][c].reveal();
    tilesRevealed_++;

    if (grid_[r][c].hasMine())
        return 1;

    if (grid_[r][c].getAdjacentMines() == 0)
        revealZeros(r, c);

    return 0;
}

void Board::revealZeros(int r, int c) {
    static int dr[8] = {-1,-1,-1,0,0,1,1,1};
    static int dc[8] = {-1,0,1,-1,1,-1,0,1};

    for (int i = 0; i < 8; i++) {
        int nr = r + dr[i];
        int nc = c + dc[i];

        if (inBounds(nr, nc) &&
            !grid_[nr][nc].isRevealed() &&
            !grid_[nr][nc].isFlagged())
        {
            grid_[nr][nc].reveal();
            tilesRevealed_++;

            if (grid_[nr][nc].getAdjacentMines() == 0)
                revealZeros(nr, nc);
        }
    }
}

bool Board::checkWin() const {
    return tilesRevealed_ == (rows_ * cols_ - mines_);
}

void Board::revealAllMines() {
    for (int r = 0; r < rows_; r++)
        for (int c = 0; c < cols_; c++)
            if (grid_[r][c].hasMine())
                grid_[r][c].reveal();
}

void Board::placeMines() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(0, rows_ * cols_ - 1);

    int placed = 0;
    while (placed < mines_) {
        int pos = dis(gen);
        int r = pos / cols_;
        int c = pos % cols_;

        if (!grid_[r][c].hasMine()) {
            grid_[r][c].setMine(true);
            placed++;
        }
    }
}

void Board::calculateAdjacentMines() {
    static int dr[8] = {-1,-1,-1,0,0,1,1,1};
    static int dc[8] = {-1,0,1,-1,1,-1,0,1};

    for (int r = 0; r < rows_; r++) {
        for (int c = 0; c < cols_; c++) {
            int count = 0;
            for (int i = 0; i < 8; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];
                if (inBounds(nr, nc) && grid_[nr][nc].hasMine())
                    count++;
            }
            grid_[r][c].setAdjacentMines(count);
        }
    }
}

bool Board::inBounds(int r, int c) const {
    return r >= 0 && r < rows_ && c >= 0 && c < cols_;
}
