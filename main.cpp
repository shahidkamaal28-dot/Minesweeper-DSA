
#include <iostream>
#include "vBoard.h"

using namespace std;

int main() {

    Board myBoard;

    bool gameRunning = true;

    while (gameRunning) {

        myBoard.showDisplayBoard();

        cout << "\n1. Reveal Cell";
        cout << "\n2. Place / Remove Flag";
        cout << "\n3. Quit Game";

        int choice;
        cout << "\n\nEnter your choice: ";
        cin >> choice;

        if (choice == 1 || choice == 2) {

            int row, col;

            cout << "Enter row (0-8): ";
            cin >> row;

            cout << "Enter column (0-8): ";
            cin >> col;

            if (choice == 1) {
                gameRunning = myBoard.revealCell(row, col);
            }
            else {
                myBoard.toggleFlag(row, col);
            }
        }
        else if (choice == 3) {
            cout << "\nGame exited!\n";
            break;
        }
        else {
            cout << "\nInvalid choice!\n";
        }
    }

    return 0;
}
