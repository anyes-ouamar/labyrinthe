#include <stdio.h>
#include <stdlib.h>
#include <time.h>         
#include "labyrinthe.h"     // Pour utiliser initializeMaze, generateMaze, printMaze

// Définir constantes pour solution
#define WALL 0
#define PATH 1
#define ENTRANCE 2
#define EXIT 3
#define VISITED 4

// Prototypes
int solveMaze(int **maze, int rows, int cols, int x, int y);
Position findEntrance(int **maze, int rows, int cols);

int main() {
    int rows, cols; // Variables pour stocker le nombre de lignes et de colonnes

    // Demander à l'utilisateur les dimensions du labyrinthe
    printf("Entrez le nombre de lignes et de colonnes : ");
    scanf("%d %d", &rows, &cols);

    // Initialiser le générateur de nombres aléatoires avec l'heure actuelle
    srand(time(NULL));

    // Allouer dynamiquement la mémoire pour un tableau 2D représentant le labyrinthe
    int **maze = (int **)malloc(rows * sizeof(int *)); // Allocation pour les lignes
    for (int i = 0; i < rows; i++) {
        maze[i] = (int *)malloc(cols * sizeof(int)); // Allocation pour chaque colonne de la ligne
    }

    // Initialiser et générer un labyrinthe
    initializeMaze(maze, rows, cols); // Initialise toutes les cases du labyrinthe
    generateMaze(maze, rows, cols);   // Crée un labyrinthe aléatoire à partir de l'initialisation

    // Afficher le labyrinthe généré à l'écran
    printf("Labyrinthe généré :\n");
    printMaze(maze, rows, cols);

    // Trouver l'entrée du labyrinthe
    Position start = findEntrance(maze, rows, cols);

    // Résoudre le labyrinthe en partant de l'entrée
    if (solveMaze(maze, rows, cols, start.x, start.y)) {
        printf("\nLabyrinthe résolu !\n"); // Si une solution est trouvée
    } else {
        printf("\nPas de solution trouvée.\n"); // Sinon
    }

    // Afficher le labyrinthe après la tentative de résolution
    printMaze(maze, rows, cols);

    // Libérer la mémoire allouée pour le labyrinthe
    for (int i = 0; i < rows; i++) {
        free(maze[i]); // Libération de chaque ligne
    }
    free(maze); // Libération du tableau de pointeurs

    return 0; // Fin du programme
}

// Fonction récursive pour résoudre le labyrinthe
int solveMaze(int **maze, int rows, int cols, int x, int y) {
    // Vérifier si la position est en dehors des limites du labyrinthe
    if (x < 0 || x >= rows || y < 0 || y >= cols)
        return 0;

    // Vérifier si la case actuelle est un mur ou déjà visitée
    if (maze[x][y] == WALL || maze[x][y] == VISITED)
        return 0;

    // Vérifier si la case actuelle est la sortie
    if (maze[x][y] == EXIT)
        return 1; // Solution trouvée

    // Sauvegarder la valeur actuelle de la case
    int temp = maze[x][y];

    // Marquer la case comme visitée pour éviter de repasser
    maze[x][y] = VISITED;

    // Essayer de se déplacer dans les quatre directions : bas, haut, droite, gauche
    if (solveMaze(maze, rows, cols, x + 1, y) || // Aller en bas
        solveMaze(maze, rows, cols, x - 1, y) || // Aller en haut
        solveMaze(maze, rows, cols, x, y + 1) || // Aller à droite
        solveMaze(maze, rows, cols, x, y - 1)) { // Aller à gauche
        return 1; // Une des directions mène à la sortie
    }

    // Aucun chemin possible depuis cette case : revenir en arrière (backtracking)
    maze[x][y] = temp;

    return 0; // Aucun chemin trouvé depuis cette case
}


