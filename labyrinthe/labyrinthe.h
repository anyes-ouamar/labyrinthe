
#ifndef LABYRINTHE_H
#define LABYRINTHE_H

typedef struct {
    int x;
    int y;
} Position;

void initializeMaze(int **maze, int rows, int cols);
void generateMaze(int **maze, int rows, int cols);
void printMaze(int **maze, int rows, int cols);
int isInside(int x, int y, int rows, int cols);
Position *neighbors(Position pos, int rows, int cols, int *count);

#endif
