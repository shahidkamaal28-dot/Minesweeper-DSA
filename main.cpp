#include <iostream>
#include "vBoard.h"

using namespace std;

int main() {

    int difficulty;
    int size, mines, maxFlags;

    // Difficulty menu
    cout << "===== MINESWEEPER =====\n";
    cout << "\nSelect Difficulty:";
    cout << "\n1. Easy (3x3)";
    cout << "\n2. Normal (9x9)";
    cout << "\n3. Hard (15x15)";

    cout << "\n\nEnter difficulty: ";
    cin >> difficulty;

    // Set board settings
    if (difficulty == 1) {
        size = 3;
        mines = 2;
        maxFlags = 2;
    }
    else if (difficulty == 2) {
        size = 9;
        mines = 10;
        maxFlags = 5;
    }
    else if (difficulty == 3) {
        size = 15;
        mines = 40;
        maxFlags = 10;
    }
    else {
        cout << "\nInvalid difficulty!\n";
        return 0;
    }

    // Create board according to selected difficulty
    Board myBoard(size, mines, maxFlags);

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

            cout << "Enter row (0-" << size - 1 << "): ";
            cin >> row;

            cout << "Enter column (0-" << size - 1 << "): ";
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

    // Display final board
    myBoard.showDisplayBoard();

    return 0;
}