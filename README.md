Minesweeper-DSA

This is our DSA project made in C++. It is a simple Minesweeper game where the player has to open cells without selecting a mine.

We made this project to practice the C++ concepts we learned in class. We also added some features to make the game better.

Features

- Three difficulty levels: Easy, Normal and Hard.
- Mines are placed randomly on the board.
- Players can use flags to mark possible mines.
- An explosion effect appears when a mine is opened.
- The game uses separate boards for storing the actual data and showing it to the player.

Difficulty Levels:

- Easy: 3×3 board, 2 mines and 2 flags.
- Normal: 9×9 board, 10 mines and 5 flags.
- Hard: 15×15 board, 40 mines and 10 flags.

Files:

- main.cpp – Main part of the game.
- vBoard.h – Contains the Board class and function declarations.
- vBoard.cpp – Contains the board-related functions and mine placement.

How to Run ?

- Open the project folder in the terminal and compile the files:

g++ main.cpp vBoard.cpp -o minesweeper.exe

Then run:

.\minesweeper.exe

Team Members

1. Danial Ali Gutumsary
2. Shahid Kamal

We worked together on this project and divided the work between us. While making it, we got practical experience with classes, objects, vectors, functions and loops in C++.
