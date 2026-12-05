
#include <iostream>
#include "vBoard.h"

using namespace std;

int main()
{
    cout << "MINESWEEPER VECTOR\n";

    Board myBoard;

    myBoard.showInternalBoard();
    myBoard.showDisplayBoard();

    return 0;
}
