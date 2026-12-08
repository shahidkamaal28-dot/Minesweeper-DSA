
#ifndef VBOARD_H
#define VBOARD_H

#include <iostream>
#include <vector>
using namespace std;

class Board {
private:
    static const int SIZE = 9;
    static const int TOTAL_MINES = 10;
    static const int MAX_FLAGS = 5;

    vector<vector<int>> board;
    vector<vector<char>> displayBoard;

    int flagsPlaced;

    void placeMines();
    void calculateNumbers();
    void explosionEffect();

public:
    Board();

    void showInternalBoard();
    void showDisplayBoard();

    bool revealCell(int row, int col);
    void toggleFlag(int row, int col);
};

#endif
