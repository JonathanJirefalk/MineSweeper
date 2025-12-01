#include "Tile.h"
#include <iostream>

using namespace std;

Tile::Tile()
    : mine_(false), revealed_(false), flagged_(false), adjacentMines_(0) {}

void Tile::setMine(bool v) {
    mine_ = v;
}
bool Tile::hasMine() const {
    return mine_;
}

void Tile::setAdjacentMines(int n) {
    adjacentMines_ = n;
}
int Tile::getAdjacentMines() const {
    return adjacentMines_;
}

void Tile::toggleFlag() {
    flagged_ = !flagged_;
}
bool Tile::isFlagged()
const { return flagged_; }

void Tile::reveal() {
    revealed_ = true;
}
bool Tile::isRevealed() const {
    return revealed_;
}

void Tile::print(bool hideMine) const {
    if (!revealed_) {
        if (flagged_) cout << "F ";
        else cout << ". ";
    }
    else {
        if (mine_) cout << "* ";
        else cout << adjacentMines_ << " ";
    }
}
