#include "vBoard.h"
#include <random>
#include <thread>
#include <chrono>

// Constructor
Board::Board(int size, int mines, int maxFlags)
    : SIZE(size),
      TOTAL_MINES(mines),
      MAX_FLAGS(maxFlags),
      flagsPlaced(0),
      revealedCells(0)
{
    board.resize(SIZE, vector<int>(SIZE, 0));
    displayBoard.resize(SIZE, vector<char>(SIZE, '#'));

    placeMines();
    calculateNumbers();
}

// Random mine placement
void Board::placeMines() {
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, SIZE - 1);

    int minesPlaced = 0;

    while (minesPlaced < TOTAL_MINES) {
        int row = dist(gen);
        int col = dist(gen);

        if (board[row][col] != -1) {
            board[row][col] = -1;
            minesPlaced++;
        }
    }

    cout << TOTAL_MINES << " mines placed successfully!\n";
}

// Calculate neighboring mines
void Board::calculateNumbers() {
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {

            if (board[row][col] == -1)
                continue;

            int count = 0;

            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {

                    int newRow = row + i;
                    int newCol = col + j;

                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE) {

                        if (board[newRow][newCol] == -1)
                            count++;
                    }
                }
            }

            board[row][col] = count;
        }
    }
}

// Display internal board
void Board::showInternalBoard() {
    cout << "\nINTERNAL BOARD:\n";

    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {

            if (board[row][col] == -1)
                cout << "* ";
            else
                cout << board[row][col] << " ";
        }
        cout << endl;
    }
}

// Display player board
void Board::showDisplayBoard() {
    cout << "\n      MINESWEEPER\n";
    cout << "Flags Used: " << flagsPlaced << "/" << MAX_FLAGS << endl;
    cout << "Flags Remaining: " << MAX_FLAGS - flagsPlaced << endl;

    cout << "\n   ";

    for (int col = 0; col < SIZE; col++)
        cout << col << " ";

    cout << endl;

    for (int row = 0; row < SIZE; row++) {
        cout << row << "  ";

        for (int col = 0; col < SIZE; col++)
            cout << displayBoard[row][col] << " ";

        cout << endl;
    }
}

// Explosion effect
void Board::explosionEffect() {
    cout << "\nWARNING! MINE DETECTED!\n";
    this_thread::sleep_for(chrono::milliseconds(700));

    cout << "\n       *\n";
    this_thread::sleep_for(chrono::milliseconds(300));

    cout << "     * BOOM *\n";
    this_thread::sleep_for(chrono::milliseconds(500));

    cout << "\n     GAME OVER!\n";
}

// Check winning condition
bool Board::checkWin() {

    int totalSafeCells = (SIZE * SIZE) - TOTAL_MINES;

    if (revealedCells == totalSafeCells) {

        cout << "\n====================\n";
        cout << "      YOU WIN!\n";
        cout << "====================\n";

        return true;
    }

    return false;
}

// Reveal selected cell
bool Board::revealCell(int row, int col) {

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        cout << "Invalid position!\n";
        return true;
    }

    if (displayBoard[row][col] == 'F') {
        cout << "This cell is flagged! Remove flag first.\n";
        return true;
    }

    if (displayBoard[row][col] != '#') {
        cout << "Cell already revealed!\n";
        return true;
    }

    // Mine detection
    if (board[row][col] == -1) {
        displayBoard[row][col] = '*';
        showDisplayBoard();
        explosionEffect();
        return false;
    }

    // Reveal safe cell
    displayBoard[row][col] = '0' + board[row][col];

    // Increase safe cell counter
    revealedCells++;

    // Check winning condition
    if (checkWin()) {
        return false;
    }

    return true;
}

// Place or remove flag
void Board::toggleFlag(int row, int col) {

    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE) {
        cout << "Invalid position!\n";
        return;
    }

    if (displayBoard[row][col] == 'F') {
        displayBoard[row][col] = '#';
        flagsPlaced--;

        cout << "Flag removed successfully!\n";
    }
    else if (displayBoard[row][col] == '#') {

        if (flagsPlaced >= MAX_FLAGS) {
            cout << "Maximum " << MAX_FLAGS << " flags allowed!\n";
            return;
        }

        displayBoard[row][col] = 'F';
        flagsPlaced++;

        cout << "Flag placed successfully!\n";
    }
    else {
        cout << "Cannot flag a revealed cell!\n";
    }
}