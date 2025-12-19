Input format
The program expects an input.txt file in the current directory with the following structure, as specified in the project handout:​

First line: two positive integers r c – number of rows and columns in the maze.

Second line: two positive integers sr sc – 1-based row and column of Tarzan’s starting cell.

Next r lines: each line has c entries, separated by spaces, where each entry is:

A direction: N, E, S, W, NE, NW, SE, or SW

X for a cell with no vine

J for Jojo’s location

Example: The provided input.txt corresponds to the original “Tarzan and Jojo” maze in the project description.​

Output format
The program writes its result to output.txt in the current directory.​

Single line of text

Sequence of moves separated by spaces

Each move is D-d where:

D is one of N, E, S, W, NE, NW, SE, SW

d is the distance 3 or 4

Example (matching the required style):​
S-4 S-3 E-3 NE-3 ...

Each move in the output path corresponds to a valid swing that:

Follows the direction of the vine in the current cell

Moves exactly 3 or 4 cells in that direction

Never leaves the maze or passes through an X cell

Ends on the cell containing J


Compilation
Using the Makefile (recommended)
From the directory containing the files, run:

make

This will compile maze.cpp and produce an executable (for example maze), as defined in the Makefile.

Without Makefile (simple one‑line compile)

g++ -std=c++17 maze.cpp -o maze

This matches the “simple command” style described in the project handout.

Run the executable:

./maze
