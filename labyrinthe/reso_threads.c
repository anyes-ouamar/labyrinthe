

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include "labyrinthe.h"

// Définir constantes pour la résolution
#define WALL 0
#define PATH 1
#define ENTRANCE 2
#define EXIT 3
#define VISITED 4

// Structure pour passer plusieurs paramètres à un thread
typedef struct {
    int **maze;  // Pointeur vers la matrice du labyrinthe
    int rows;    // Nombre de lignes du labyrinthe
    int cols;    // Nombre de colonnes du labyrinthe
    int x;       // Position actuelle x
    int y;       // Position actuelle y
} ThreadArgs;

// Mutex pour protéger la variable globale foundExit
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
int foundExit = 0; // Indicateur global : 1 si la sortie a été trouvée

// Prototypes
void *solveMazeThread(void *args);
Position findEntrance(int **maze, int rows, int cols);

// Fonction principale
int main() {
    int rows, cols;
    printf("Entrez le nombre de lignes et de colonnes : ");
    scanf("%d %d", &rows, &cols);

    srand(time(NULL)); // Initialiser la graine de génération aléatoire

    // Allouer dynamiquement un tableau 2D pour le labyrinthe
    int **maze = (int **)malloc(rows * sizeof(int *));
    for (int i = 0; i < rows; i++) {
        maze[i] = (int *)malloc(cols * sizeof(int));
    }

    // Générer et afficher le labyrinthe
    initializeMaze(maze, rows, cols);
    generateMaze(maze, rows, cols);
    printf("Labyrinthe généré :\n");
    printMaze(maze, rows, cols);

    // Trouver l'entrée du labyrinthe
    Position start = findEntrance(maze, rows, cols);

    // Préparer les arguments pour le premier thread
    ThreadArgs *startArgs = malloc(sizeof(ThreadArgs));
    startArgs->maze = maze;
    startArgs->rows = rows;
    startArgs->cols = cols;
    startArgs->x = start.x;
    startArgs->y = start.y;

    pthread_t firstThread; // Premier thread de résolution

    // Lancer la recherche avec le premier thread
    pthread_create(&firstThread, NULL, solveMazeThread, startArgs);

    // Attendre que le thread principal se termine
    pthread_join(firstThread, NULL);

    // Vérifier si la sortie a été trouvée
    if (foundExit) {
        printf("\nLabyrinthe résolu par des threads !\n");
    } else {
        printf("\nPas de solution trouvée.\n");
    }

    // Afficher l'état final du labyrinthe
    printMaze(maze, rows, cols);

    // Libérer la mémoire allouée
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);

    return 0;
}

// Fonction exécutée par chaque thread
void *solveMazeThread(void *args) {
    ThreadArgs *targs = (ThreadArgs *)args; // Caster les arguments

    int x = targs->x;    // Position actuelle
    int y = targs->y;
    int rows = targs->rows;
    int cols = targs->cols;
    int **maze = targs->maze;

    // Si la sortie a déjà été trouvée par un autre thread, arrêter
    pthread_mutex_lock(&mutex);
    if (foundExit) {
        pthread_mutex_unlock(&mutex);
        free(targs);
        pthread_exit(NULL);
    }
    pthread_mutex_unlock(&mutex);

    // Vérifier si la position est valide (pas hors limites, pas un mur)
    if (x < 0 || x >= rows || y < 0 || y >= cols ||
        maze[x][y] == WALL || maze[x][y] == VISITED) {
        free(targs);
        pthread_exit(NULL);
    }

    // Vérifier si la case actuelle est la sortie
    if (maze[x][y] == EXIT) {
        pthread_mutex_lock(&mutex);
        foundExit = 1; // Marquer que la sortie a été trouvée
        pthread_mutex_unlock(&mutex);
        free(targs);
        pthread_exit(NULL);
    }

    // Marquer la cellule actuelle comme visitée
    pthread_mutex_lock(&mutex);
    int temp = maze[x][y];
    maze[x][y] = VISITED;
    pthread_mutex_unlock(&mutex);

    pthread_t threads[4];       // Un thread pour chaque direction
    ThreadArgs *newArgs[4];     // Arguments pour chaque thread

    // Tableaux de direction : droite, bas, gauche, haut
    int dx[] = {0, 1, 0, -1}; 
    int dy[] = {1, 0, -1, 0};

    // Explorer dans 4 directions
    for (int i = 0; i < 4; i++) {
        newArgs[i] = malloc(sizeof(ThreadArgs));
        newArgs[i]->maze = maze;
        newArgs[i]->rows = rows;
        newArgs[i]->cols = cols;
        newArgs[i]->x = x + dx[i];
        newArgs[i]->y = y + dy[i];

        pthread_create(&threads[i], NULL, solveMazeThread, newArgs[i]);
    }

    // Attendre la fin de tous les threads créés
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    free(targs); // Libérer les arguments
    pthread_exit(NULL);
}
