#ifndef TILE_H
#define TILE_H

class Tile {
public:
    Tile();

    void setMine(bool v);
    bool hasMine() const;

    void setAdjacentMines(int n);
    int getAdjacentMines() const;

    void toggleFlag();
    bool isFlagged() const;

    void reveal();
    bool isRevealed() const;

    void print(bool hideMine) const;

private:
    bool mine_;
    bool revealed_;
    bool flagged_;
    int adjacentMines_;
};

#endif
