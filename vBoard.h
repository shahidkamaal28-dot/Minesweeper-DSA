
#ifndef BOARD_H
#define BOARD_H

#include <vector>

class Board
{
private:
    static const int SIZE = 9;
    static const int TOTAL_MINES = 10;

    std::vector<std::vector<int>> board;
    std::vector<std::vector<char>> displayBoard;

    void placeMines();
    void calculateNumbers();

public:
    Board();

    void showInternalBoard();
    void showDisplayBoard();
    bool revealCell(int row, int col);
};

#endif
