#include "Game.h"
#include <iostream>
#include <sstream>

using namespace std;

Game::Game()
    : board_(make_unique<Board>(ROWS, COLS, MINES)) {}

void Game::run() {
    cout << "Welcome to My Minesweeper Game!\n";
    cout << "Rows are labeled a-f, and columns 1-6\n";

    bool gameOver = false;

    while (!gameOver) {
        board_->printBoard(true);

        cout << "\nTo Reveal a square input: r row column";
        cout << "\nTo Flag a square input: f row column";

        cout << "\nEnter command: ";
        string line;
        getline(cin, line);

        auto tokens = split(line);
        if (tokens.empty()) continue;

        string cmd = tokens[0];

        if (cmd == "r") {
            if (tokens.size() != 3) {
                cout << "Wrong input! Do like this: r <row> <col>\n";
                cout << "Example: r a 2\n";
                continue;
            }

            int r, c;
            if (!parseRow(tokens[1], r)) {
                cout << "Invalid row. Use a-f.\n";
                continue;
            }
            if (!parseInt(tokens[2], c) || c < 1 || c > 6) {
                cout << "Invalid column. Use 1-6.\n";
                continue;
            }
            c--; // makes numbers correct to index (0-5 instead of 1-6)

            if (!validateCoords(r, c)) continue;

            int result = board_->reveal(r, c);

            if (result == 1) {
                cout << "\nYou hit a mine.\n";
                board_->revealAllMines();
                board_->printBoard(true);
                gameOver = true;
            }
            else if (board_->checkWin()) {
                cout << "\nCongratulations! You won!\n";
                board_->printBoard(true);
                gameOver = true;
            }

        }
        else if (cmd == "f") {
            if (tokens.size() != 3) {
                cout << "Wrong input! Do like this: f <row> <col>\n";
                cout << "Example: f a 2\n";
                continue;
            }

            int r, c;
            if (!parseRow(tokens[1], r)) {
                cout << "Invalid row. Use a-f.\n";
                continue;
            }
            if (!parseInt(tokens[2], c) || c < 1 || c > 6) {
                cout << "Invalid column. Use 1-6.\n";
                continue;
            }
            c--;

            if (!validateCoords(r, c)) continue;

            board_->flagToggle(r, c);
        }
        else {
            cout << "Unknown command.\n";
        }
    }
}

bool Game::validateCoords(int r, int c) {
    return (r >= 0 && r < ROWS && c >= 0 && c < COLS);
}

bool Game::parseInt(const string &s, int &out) {
    try {
        size_t idx;
        out = stoi(s, &idx);
        return idx == s.size();
    } catch (...) {
        return false;
    }
}

bool Game::parseRow(const string &s, int &row) {
    if (s.size() != 1) return false;
    char ch = tolower(s[0]);

    if (ch < 'a' || ch > 'f') return false;

    row = ch - 'a'; // converts from a - f to 0 - 5
    return true;
}

vector<string> Game::split(const string &s) {
    istringstream iss(s);
    vector<string> tokens;
    string t;
    while (iss >> t) tokens.push_back(t);
    return tokens;
}
