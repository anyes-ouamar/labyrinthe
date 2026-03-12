#include "labyrinthe.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



// Constantes pour représenter les éléments du labyrinthe
#define WALL 0
#define PATH 1
#define ENTRANCE 2
#define EXIT 3

// main pour tester le générateur de labyrinthe
//int main() {
//    int rows, cols;
//
//    printf("Entrez le nombre de lignes et de colonnes : ");
//   scanf("%d %d", &rows, &cols);
//
//   srand(time(NULL)); // Initialiser le générateur aléatoire
//
//    // Allocation dynamique du labyrinthe
//   int **maze = (int **)malloc(rows * sizeof(int *));
//    for (int i = 0; i < rows; i++) {
//        maze[i] = (int *)malloc(cols * sizeof(int));
//    }
//
//    initializeMaze(maze, rows, cols); // Remplir avec des murs
//    generateMaze(maze, rows, cols);   // Générer chemins, entrée et sortie
//    printMaze(maze, rows, cols);      // Afficher le labyrinthe
//
//    // Libérer la mémoire
//    for (int i = 0; i < rows; i++) {
//        free(maze[i]);
//    }
//   free(maze);
//
//    return 0;
//}

// Fonction pour initialiser le labyrinthe avec uniquement des murs
void initializeMaze(int **maze, int rows, int cols) {
    for (int i = 0; i < rows; i++) {          // Parcourir toutes les lignes
        for (int j = 0; j < cols; j++) {       // Parcourir toutes les colonnes
            maze[i][j] = WALL;                 // Mettre un mur dans chaque case
        }
    }
}

// Fonction pour générer le labyrinthe
void generateMaze(int **maze, int rows, int cols) {
    Position *walls = malloc(rows * cols * sizeof(Position)); // Liste pour stocker les murs à explorer
    int wallCount = 0; // Nombre actuel de murs à explorer

    // Choisir une position de départ sur le bord gauche
    int startX = 1 + rand() % (rows - 2);  // Entre 1 et rows-2 pour éviter les bords
    maze[startX][0] = ENTRANCE;            // Marquer comme entrée
    maze[startX][1] = PATH;                // Le premier chemin après l'entrée

    walls[wallCount++] = (Position){startX, 2}; // Ajouter le premier mur adjacent au chemin

    // Algorithme basé sur Prim pour créer un labyrinthe
    while (wallCount > 0) {
        int idx = rand() % wallCount;       // Choisir un mur aléatoire
        Position current = walls[idx];      // Mur sélectionné

        int count;
        Position *nbs = neighbors(current, rows, cols, &count); // Trouver les voisins valides

        int pathNeighbors = 0;              // Compter les voisins qui sont des chemins
        for (int i = 0; i < count; i++) {
            if (maze[nbs[i].x][nbs[i].y] == PATH || maze[nbs[i].x][nbs[i].y] == ENTRANCE)
                pathNeighbors++;
        }

        // Si exactement un voisin est un chemin, transformer ce mur en chemin
        if (pathNeighbors == 1) {
            maze[current.x][current.y] = PATH; // Ouvrir ce mur

            Position *nextWalls = neighbors(current, rows, cols, &count); // Ajouter ses murs adjacents
            for (int i = 0; i < count; i++) {
                if (maze[nextWalls[i].x][nextWalls[i].y] == WALL) {
                    walls[wallCount++] = nextWalls[i]; // Ajouter à la liste de murs
                }
            }
            free(nextWalls); // Nettoyer la mémoire temporaire
        }

        // Remplacer le mur utilisé par le dernier mur de la liste
        walls[idx] = walls[--wallCount];
        free(nbs); // Nettoyer la mémoire temporaire
    }

    // Créer la sortie sur la bordure droite
    int exitRow;
    do {
        exitRow = 1 + rand() % (rows - 2); // Chercher une ligne qui est un chemin
    } while (maze[exitRow][cols - 2] != PATH);
    maze[exitRow][cols - 1] = EXIT; // Marquer comme sortie

    free(walls); // Libérer la mémoire de la liste de murs
}

// Fonction pour retourner les voisins valides (haut, bas, gauche, droite)
Position *neighbors(Position pos, int rows, int cols, int *count) {
    Position *nbs = malloc(4 * sizeof(Position)); // Allouer de la place pour maximum 4 voisins
    *count = 0; // Initialiser le compteur

    int dx[] = {-1, 1, 0, 0}; // Déplacement en x pour haut, bas, gauche, droite
    int dy[] = {0, 0, -1, 1}; // Déplacement en y

    for (int i = 0; i < 4; i++) {
        int nx = pos.x + dx[i]; // Calculer la nouvelle position en x
        int ny = pos.y + dy[i]; // Calculer la nouvelle position en y
        if (isInside(nx, ny, rows, cols)) {
            nbs[(*count)++] = (Position){nx, ny}; // Ajouter si valide
        }
    }

    return nbs; // Retourner la liste des voisins
}

// Fonction pour vérifier si une position est dans les limites valides du labyrinthe
int isInside(int x, int y, int rows, int cols) {
    return x > 0 && x < rows-1 && y > 0 && y < cols-1; // Doit être strictement à l'intérieur
}

// Fonction pour afficher le labyrinthe à l'écran
void printMaze(int **maze, int rows, int cols) {
    for (int i = 0; i < rows; i++) {       // Parcourir les lignes
        for (int j = 0; j < cols; j++) {    // Parcourir les colonnes
            printf("%d ", maze[i][j]);      // Afficher la valeur de la cellule
        }
        printf("\n"); // Nouvelle ligne après chaque ligne
    }
}

// Fonction pour trouver l'entrée du labyrinthe
Position findEntrance(int **maze, int rows, int cols) {
    Position entrance; // Structure pour stocker la position de l'entrée

    // Parcourir la premiere colonne du labyrinthe pour trouver la case marquée comme ENTRANCE
    for (int i = 0; i < rows; i++) {
          if (maze[i][0] == ENTRANCE) {
              entrance.x = i; 
              entrance.y = 0; 
              return entrance; // Retourner la position trouvée
          }
    }
    return entrance;
}
