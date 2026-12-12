#ifndef VBOARD_H
#define VBOARD_H

#include <iostream>
#include <vector>

using namespace std;

class Board
{
private:
    int SIZE;
    int TOTAL_MINES;
    int MAX_FLAGS;

    vector<vector<int>> board;
    vector<vector<char>> displayBoard;

    int flagsPlaced;
    int revealedCells;

    void placeMines();
    void calculateNumbers();
    void explosionEffect();

    bool checkWin();

public:
    Board(int size, int mines, int maxFlags);

    void showInternalBoard();
    void showDisplayBoard();

    bool revealCell(int row, int col);
    void toggleFlag(int row, int col);
};

#endif