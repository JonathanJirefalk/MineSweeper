#ifndef GAME_H
#define GAME_H

#include <memory>
#include <string>
#include <vector>
#include "Board.h"

class Game {
public:
    Game();

    void run();

private:
    std::unique_ptr<Board> board_;
    static constexpr int ROWS = 6;
    static constexpr int COLS = 6;
    static constexpr int MINES = 6;

    static bool validateCoords(int r, int c);
    static bool parseInt(const std::string &s, int &out);
    static bool parseRow(const std::string &s, int &row);
    static std::vector<std::string> split(const std::string &s);
};

#endif
