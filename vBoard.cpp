#include <iostream>
#include <random>
#include <iomanip>
#include "vBoard.h"

using namespace std;

// Constructor: dono boards initialize karta hai
Board::Board()
{
    board = vector<vector<int>>(SIZE, vector<int>(SIZE, 0));

    displayBoard = vector<vector<char>>(
        SIZE, vector<char>(SIZE, '#')
    );

    placeMines();
    calculateNumbers();
}

// Randomly mines place karta hai
void Board::placeMines()
{
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> dist(0, SIZE - 1);

    int placed = 0;

    while (placed < TOTAL_MINES)
    {
        int row = dist(gen);
        int col = dist(gen);

        if (board[row][col] != -1)
        {
            board[row][col] = -1;
            placed++;
        }
    }
    cout<< "Total Mines Placed: " << placed << endl;
}

// Har cell ke around mines count karta hai
void Board::calculateNumbers()
{
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] == -1)
                continue;

            int count = 0;

            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int newRow = i + r;
                    int newCol = j + c;

                    if (newRow >= 0 && newRow < SIZE &&
                        newCol >= 0 && newCol < SIZE)
                    {
                        if (board[newRow][newCol] == -1)
                            count++;
                    }
                }
            }

            board[i][j] = count;
        }
    }
}

// Testing ke liye actual board show karta hai
void Board::showInternalBoard()
{
    cout << "\nINTERNAL BOARD (Testing Only)\n\n";

    cout << "    ";
    for (int j = 0; j < SIZE; j++)
        cout << setw(3) << j;

    cout << "\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << setw(3) << i << " ";

        for (int j = 0; j < SIZE; j++)
        {
            if (board[i][j] == -1)
                cout << setw(3) << "*";
            else
                cout << setw(3) << board[i][j];
        }

        cout << "\n";
    }
}

// Player ka hidden board show karta hai
void Board::showDisplayBoard()
{
    cout << "\nPLAYER BOARD\n\n";

    cout << "    ";
    for (int j = 0; j < SIZE; j++)
        cout << setw(3) << j;

    cout << "\n";

    for (int i = 0; i < SIZE; i++)
    {
        cout << setw(3) << i << " ";

        for (int j = 0; j < SIZE; j++)
            cout << setw(3) << displayBoard[i][j];

        cout << "\n";
    }
}

// Player ki selected cell reveal karta hai
bool Board::revealCell(int row, int col)
{
    // Check position
    if (row < 0 || row >= SIZE || col < 0 || col >= SIZE)
    {
        cout << "Invalid position!" << endl;
        return true;
    }

    // Check if already revealed
    if (displayBoard[row][col] != '#')
    {
        cout << "Cell already revealed!" << endl;
        return true;
    }

    // Check mine
    if (board[row][col] == -1)
    {
        displayBoard[row][col] = '*';
        cout << "BOOM! Mine found. Game Over!" << endl;
        return false;
    }

    // Reveal safe cell
    displayBoard[row][col] = '0' + board[row][col];

    return true;
}