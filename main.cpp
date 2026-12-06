#include <iostream>
#include "vBoard.h"

using namespace std;

int main()
{
    Board myBoard;

    int row, col;
    bool gameRunning = true;

    cout << "===== MINESWEEPER =====" << endl;

    //myBoard.showInternalBoard();

    while (gameRunning)
    {
        myBoard.showDisplayBoard();

        cout << "\nEnter row (0-8): ";
        cin >> row;

        cout << "Enter column (0-8): ";
        cin >> col;

        gameRunning = myBoard.revealCell(row, col);
    }

    myBoard.showDisplayBoard();

    cout << "\nThanks for playing!" << endl;

    return 0;
}